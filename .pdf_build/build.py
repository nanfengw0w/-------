# -*- coding: utf-8 -*-
"""Markdown study notes -> single A4 print-ready PDF book (cover + TOC + body)."""
import os, re, html, json, datetime, unicodedata
from pathlib import Path

from markdown_it import MarkdownIt
from pygments import highlight
from pygments.lexers import get_lexer_by_name, TextLexer
from pygments.formatters import HtmlFormatter
from playwright.sync_api import sync_playwright
import fitz

ROOT = Path(r"D:\Study\新一代康复训练")
BUILD = ROOT / ".pdf_build"
BUILD.mkdir(exist_ok=True)
MODE = os.environ.get("BOOK_MODE", "single").strip().lower()
OUT = ROOT / ("新一代康复训练-学习笔记-A4双面装订版.pdf" if MODE == "duplex"
              else "新一代康复训练-学习笔记-A4打印版.pdf")
BOOK_TITLE = "新一代康复训练"
BOOK_SUB = "C++ 算法学习笔记 · 全书合集"

# 书的结构：做题笔记章节在前，用法速查作为附录放在最后。
# docs 元素：(文件夹, 文件名[, 显示标题覆盖])；文件夹为 "@build" 表示 .pdf_build 下的合并稿。
BOOK = [
    {"title": "哈希表与哈希技巧", "desc": "哈希函数设计、容器选型、原地哈希（索引映射）、摩尔投票与高频题解。",
     "docs": [("哈希相关", "code_artifact (8).md")]},
    {"title": "链表与指针技巧", "desc": "指针底层心智模型、虚拟头节点、区间翻转与递归拼接。",
     "docs": [("链表技巧", "c_k.md")]},
    {"title": "栈与队列", "desc": "单调栈三大模板、string 模拟栈、精度与排序细节。",
     "docs": [("栈与队列", "code_artifact (5).md")]},
    {"title": "堆与优先队列", "desc": "Top K、数据流第 K 大、对顶堆求中位数、多路归并。",
     "docs": [("堆", "code_artifact.md")]},
    {"title": "二叉树基础遍历", "desc": "DFS / BFS 框架与层序遍历的通用写法。",
     "docs": [("二叉树基础", "dfs_bfs.md")]},
    {"title": "二叉树递归思维", "desc": "「遍历」与「分解问题」两大递归思维与高频题。",
     "docs": [("二叉树递归遍历", "code_artifact (1).md")]},
    {"title": "二叉搜索树", "desc": "BST 性质、验证、构造与区间边界处理。",
     "docs": [("二叉搜索树", "bst.md")]},
    {"title": "图论算法", "desc": "图遍历、环检测、二分图、拓扑排序、并查集与最小生成树。",
     "docs": [("图", "BFS&DFS模板.md", "BFS / DFS 模板：所有可能的路径（797）"),
              ("图", "mst.md")]},
    {"title": "网格 DFS", "desc": "二维网格 FloodFill（淹没法）模板、边界预处理与岛屿系列（200 / 695 / 1254）。",
     "docs": [("深度优先", "dfs.md")]},
    {"title": "最短路径", "desc": "Dijkstra / Bellman-Ford / SPFA / Floyd 选型、建图与板子题。",
     "docs": [("最短路径", "code_artifact (6).md")]},
    {"title": "回溯算法", "desc": "子集 / 组合 / 排列 / 分割四大变体与棋盘网格约束（14 题）。",
     "docs": [("回溯算法", "code_artifact (7).md")]},
    {"title": "动态规划", "desc": "五步曲、六大模型、八大母题，以及新增的模板库与多解法进阶笔记。",
     "docs": [("@build", "dp_merged.md", "算法学习笔记：动态规划（DP）核心心法与模板全集")]},
    {"title": "C++ 用法速查", "desc": "容器、算法与语法层面的查阅手册，考前翻这几页就够。",
     "appendix": True,
     "docs": [("哈希相关", "cpp_unordered_map_complete_guide.md"),
              ("堆", "priority_queue.md"),
              ("栈与队列", "sort完整用法&lambda.md"),
              ("链表技巧", "指针简单笔记.md"),
              ("哈希相关", "sring.md", "string 常用 API 速记")]},
]
MERGED_DOCS = [("动态规划", "code_artifact (10).md")]

BT = chr(96) * 3
HL_FMT = HtmlFormatter(nowrap=True, style="friendly")
MD = MarkdownIt("commonmark", {"html": True, "linkify": False}).enable("table").enable("strikethrough")

SUP = {"0": "\u2070", "1": "\u00b9", "2": "\u00b2", "3": "\u00b3", "4": "\u2074",
       "5": "\u2075", "6": "\u2076", "7": "\u2077", "8": "\u2078", "9": "\u2079"}
SUB = {"0": "\u2080", "1": "\u2081", "2": "\u2082", "3": "\u2083", "4": "\u2084",
       "5": "\u2085", "6": "\u2086", "7": "\u2087", "8": "\u2088", "9": "\u2089"}
MATH_FIX = [("\\times", "\u00d7"), ("\\cdot", "\u00b7"), ("\\le", "\u2264"), ("\\leq", "\u2264"),
            ("\\ge", "\u2265"), ("\\geq", "\u2265"), ("\\approx", "\u2248"),
            ("\\rightarrow", "\u2192"), ("\\to", "\u2192"), ("\\lfloor", "\u230a"),
            ("\\rfloor", "\u230b"), ("\\lceil", "\u2308"), ("\\rceil", "\u2309"),
            ("\\log", "log"), ("\\max", "max"), ("\\min", "min"), ("\\sum", "\u03a3")]


def math_to_html(tok):
    s = html.unescape(tok)
    s = re.sub(r"\\text\{([^{}]*)\}", r"\1", s)
    for a, b in MATH_FIX:
        s = s.replace(a, b)
    s = re.sub(r"\^\{?(\d)\}?", lambda m: SUP.get(m.group(1), m.group(1)), s)
    s = re.sub(r"_\{?(\d)\}?", lambda m: SUB.get(m.group(1), m.group(1)), s)
    s = s.replace("{", "").replace("}", "").replace("\\", "")
    return '<i class="math">' + html.escape(s.strip()) + "</i>"


def convert_math(htmlstr):
    parts = re.split(r"(<pre[\s\S]*?</pre>)", htmlstr)
    out = []
    for part in parts:
        if part.startswith("<pre"):
            out.append(part)
            continue
        sub = re.split(r'(<code[\s\S]*?</code>|<i class="math">[\s\S]*?</i>)', part)
        buf = []
        for chunk in sub:
            if chunk.startswith("<code") or chunk.startswith('<i class="math"'):
                buf.append(chunk)
            else:
                buf.append(re.sub(r"\$([^$\n]{1,80})\$", lambda m: math_to_html(m.group(1)), chunk))
        out.append("".join(buf))
    return "".join(out)


def strip_tags(s):
    s = re.sub(r"<[^>]+>", "", s)
    return re.sub(r"\s+", " ", html.unescape(s)).strip()


def clean_title(s):
    s = strip_tags(s)
    s = s.replace(chr(96), "")
    s = re.sub(r"\*\*(.+?)\*\*", r"\1", s)
    s = re.sub(r"\[(.+?)\]\([^)]*\)", r"\1", s)
    return re.sub(r"\s+", " ", s).strip()


def _render_fence(self, tokens, idx, options, env):
    tok = tokens[idx]
    info = (tok.info or "").strip()
    lang = info.split()[0] if info else ""
    code = tok.content
    try:
        lexer = get_lexer_by_name(lang) if lang else TextLexer()
    except Exception:
        lexer = TextLexer()
    body = highlight(code, lexer, HL_FMT).rstrip("\n")
    n = code.rstrip("\n").count("\n") + 1
    cls = "hl keep" if n <= 15 else "hl"
    return '<div class="' + cls + '"><pre>' + body + "</pre></div>" + "\n"


MD.add_render_rule("fence", _render_fence)


def md_to_html(text):
    return MD.render(text)


def read_md(path):
    return Path(path).read_text(encoding="utf-8", errors="replace").replace("\r\n", "\n")


def doc_title(raw, fallback):
    for line in raw.split("\n"):
        if line.startswith("# "):
            return clean_title(line[2:])
    return clean_title(fallback)


def demote_headings(text):
    """Push every h2..h5 down one level (used when appending notes under a bridge heading)."""
    out = []
    in_fence = False
    for line in text.split("\n"):
        if line.strip().startswith(BT):
            in_fence = not in_fence
            out.append(line)
            continue
        if not in_fence:
            m = re.match(r"^(#{2,5})\s+(\S.*)$", line)
            if m:
                line = "#" * (len(m.group(1)) + 1) + " " + m.group(2)
        out.append(line)
    return "\n".join(out)


def prepare_dp_merged():
    """Keep the original DP summary and append the newer DP notes underneath it."""
    base_path = ROOT / "dp.md"
    base = read_md(base_path)
    extra_parts = []
    for folder, fname in MERGED_DOCS:
        p = ROOT / folder / fname
        if not p.exists():
            continue
        txt = read_md(p)
        txt = re.sub(r"^#\s+.*?\n", "", txt, count=1)      # drop the extra file's own h1
        extra_parts.append(demote_headings(txt).strip())
    if not extra_parts:
        merged = base
    else:
        bridge = "## 续篇 · 核心模板库与多解法进阶（新增）"
        merged = base.rstrip() + "\n\n" + bridge + "\n\n" + "\n\n".join(extra_parts) + "\n"
    out = BUILD / "dp_merged.md"
    out.write_text(merged, encoding="utf-8")
    return out


def resolve_doc(spec):
    folder, fname = spec[0], spec[1]
    override = spec[2] if len(spec) > 2 else None
    if folder == "@build":
        p = BUILD / fname
        display_folder = ""
    else:
        p = (ROOT / folder / fname) if folder else (ROOT / fname)
        display_folder = folder
    raw = read_md(p)
    return {"folder": display_folder, "fname": fname, "path": p, "raw": raw,
            "title": clean_title(override) if override else doc_title(raw, fname[:-3])}


def build_sections():
    prepare_dp_merged()
    chapters = []
    num = 0
    for conf in BOOK:
        is_appendix = bool(conf.get("appendix"))
        if not is_appendix:
            num += 1
        chapters.append({
            "num": num,
            "appendix": is_appendix,
            "title": conf["title"],
            "desc": conf["desc"],
            "docs": [resolve_doc(s) for s in conf["docs"]],
        })
    return chapters


TICK = chr(96)


def bold_to_html(text):
    """Convert **bold** to <strong> outside fenced/inline code.

    Works across line breaks inside a paragraph, which is where CommonMark's
    CJK punctuation flanking rules normally drop the emphasis markers.
    """
    chunks = []           # (is_code, text)
    buf = []
    in_fence = False
    for line in text.split("\n"):
        is_fence_line = line.strip().startswith(BT)
        if is_fence_line and not in_fence:
            if buf:
                chunks.append((False, "\n".join(buf)))
            buf = [line]
            in_fence = True
        elif is_fence_line and in_fence:
            buf.append(line)
            chunks.append((True, "\n".join(buf)))
            buf = []
            in_fence = False
        else:
            buf.append(line)
    if buf:
        chunks.append((in_fence, "\n".join(buf)))

    out = []
    for is_code, chunk in chunks:
        if is_code:
            out.append(chunk)
            continue
        paras = re.split(r"(\n[ \t]*\n)", chunk)      # keep paragraph separators
        for pi, para in enumerate(paras):
            if re.fullmatch(r"\n[ \t]*\n", para):
                continue
            # shield inline code spans so bold pairing can run across them
            spans = []

            def _shield(m):
                spans.append(m.group(0))
                return "\ue000%d\ue001" % (len(spans) - 1)

            shielded = re.sub(TICK + r"[^" + TICK + r"\n]+" + TICK, _shield, para)
            shielded = re.sub(r"\*\*(.+?)\*\*", r"<strong>\1</strong>", shielded, flags=re.S)
            para = re.sub("\ue000" + r"(\d+)" + "\ue001",
                          lambda m: spans[int(m.group(1))], shielded)
            paras[pi] = para
        out.append("".join(paras))
    return "\n".join(out)


def section_body_html(doc, seq):
    body = re.sub(r"^#\s+.*?\n", "", doc["raw"], count=1)
    body = bold_to_html(body)
    out = md_to_html(body)
    out = convert_math(out)
    heads = []

    def repl(m):
        lvl = int(m.group(1))
        attrs = m.group(2) or ""
        inner = m.group(3)
        lvl_out = 2 if lvl == 1 else lvl          # demote stray in-doc h1 to h2
        txt = clean_title(inner)
        pre = ""
        if lvl_out <= 2:
            mid = "M%d" % seq[0]
            seq[0] += 1
            pre = '<span class="pm">[[[%s]]]</span>' % mid
            heads.append({"level": lvl_out, "text": txt, "marker": mid})
        return '<h%d%s>%s%s</h%d>' % (lvl_out, attrs, pre, inner, lvl_out)

    out = re.sub(r"<h([1-6])((?:\s[^>]*)?)>([\s\S]*?)</h\1>", repl, out)
    # keep short code blocks on one page
    def keep(m):
        inner = m.group(1)
        n = inner.count("\n") + 1
        if n <= 15:
            return '<div class="hl keep"><pre>' + inner + "</pre></div>"
        return m.group(0)

    out = re.sub(r'<div class="hl"><pre>([\s\S]*?)</pre></div>', keep, out)
    doc["heads"] = heads
    return out


def assemble_body(chapters, fillers=()):
    parts, toc_entries = [], []
    stats = {"code_blocks": 0, "chars": 0, "docs": 0, "code_lines": 0}
    seq = [1]
    for ch_index, ch in enumerate(chapters):
        if ch_index in fillers:
            parts.append('<div class="filler"></div>')
        cmarker = "M%d" % seq[0]; seq[0] += 1
        ch["marker"] = cmarker
        if ch["appendix"]:
            ch["head"] = "附录"
            ch["chlabel"] = "APPENDIX"
            ch["docprefix"] = "A"
            toc_text = "附录　%s" % ch["title"]
        else:
            ch["head"] = "第 %d 章" % ch["num"]
            ch["chlabel"] = "CHAPTER %02d" % ch["num"]
            ch["docprefix"] = "%d" % ch["num"]
            toc_text = "第 %d 章　%s" % (ch["num"], ch["title"])
        toc_entries.append({"level": 1, "text": toc_text, "marker": cmarker})
        items = "".join('<li><span class="cn">%s.%d</span>%s</li>' % (ch["docprefix"], i + 1, html.escape(d["title"]))
                        for i, d in enumerate(ch["docs"]))
        parts.append(
            '<section class="chapter"><div class="chinner">'
            '<div class="chlabel">%s</div>'
            '<h1 class="chtitle"><span class="pm">[[[%s]]]</span>%s</h1>'
            '<div class="chrule"></div>'
            '<p class="chdesc">%s</p><ul class="chlist">%s</ul>'
            '</div></section>' % (ch["chlabel"], cmarker, html.escape(ch["title"]), html.escape(ch["desc"]), items))

        for i, doc in enumerate(ch["docs"]):
            doc["label"] = "%s.%d" % (ch["docprefix"], i + 1)
            smarker = "M%d" % seq[0]; seq[0] += 1
            doc["marker"] = smarker
            toc_entries.append({"level": 2, "text": "%s　%s" % (doc["label"], doc["title"]), "marker": smarker})
            content = section_body_html(doc, seq)
            src = (doc["folder"] + " / " if doc["folder"] else "") + doc["fname"]
            ncode = doc["raw"].count(BT + "cpp") + doc["raw"].count(BT + "text")
            stats["code_blocks"] += ncode
            stats["code_lines"] += sum(1 for l in doc["raw"].split("\n") if l.strip())
            stats["chars"] += len(re.sub(r"\s", "", doc["raw"]))
            stats["docs"] += 1
            parts.append(
                '<section class="doc"><div class="dochead">'
                '<div class="doclabel">%s</div>'
                '<h1 class="doctitle"><span class="pm">[[[%s]]]</span>%s</h1>'
                '<div class="docsrc">%s</div></div>%s</section>' % (
                    doc["label"], smarker, html.escape(doc["title"]), html.escape(src), content))
            for h in doc["heads"]:
                if h["level"] == 2:
                    toc_entries.append({"level": 3, "text": h["text"], "marker": h["marker"]})
    stats["chapters"] = sum(1 for c in chapters if not c["appendix"])
    stats["appendix"] = sum(1 for c in chapters if c["appendix"])
    return "".join(parts), toc_entries, stats


BASE_CSS = """
@page { size: A4; margin: 20mm 17mm 17mm 17mm; }
* { box-sizing: border-box; }
html { -webkit-print-color-adjust: exact; print-color-adjust: exact; }
body {
  font-family: "SimSun", "Songti SC", "Source Han Serif SC", serif;
  font-size: 10.4pt; line-height: 1.75; color: #1b1f24; margin: 0; text-align: left;
}
h1, h2, h3, h4, h5, h6 { font-family: "Microsoft YaHei", "PingFang SC", sans-serif; }
p { margin: 0 0 5.5pt 0; orphans: 2; widows: 2; }
strong { font-weight: 700; color: #10263d; }
em { font-style: normal; }
a { color: #1b4f7a; text-decoration: none; }
ul, ol { margin: 3pt 0 6pt 0; padding-left: 15pt; }
li { margin: 2pt 0; orphans: 2; widows: 2; }
li::marker { color: #7d8b99; }
hr { border: 0; border-top: 0.5pt solid #e8edf2; margin: 9pt 0; }
blockquote {
  margin: 6pt 0; padding: 4.5pt 9pt 4.5pt 10pt; background: #f4f8fb;
  border-left: 2.4pt solid #86a8c6; color: #23405b; font-size: 9.9pt;
}
blockquote p { margin: 2pt 0; }
i.math { font-family: "Cambria", "Times New Roman", serif; padding: 0 1pt; }
code {
  font-family: "Consolas", "Microsoft YaHei", monospace;
  font-size: 0.88em; background: #f0f3f7; color: #96304a; padding: 0 1.5pt;
  border-radius: 1.5pt;
}
table {
  width: 100%; border-collapse: collapse; margin: 7pt 0 9pt 0; font-size: 9.2pt;
  font-family: "Microsoft YaHei", sans-serif; line-height: 1.5;
  break-inside: avoid;
}
th, td { border: 0.6pt solid #c9d4df; padding: 2.8pt 4.5pt; vertical-align: top; text-align: left; }
th { background: #eaf1f7; font-weight: 700; color: #14324d; }
tbody tr:nth-child(2n) { background: #fafcfd; }
.hl {
  background: #f7f9fb; border: 0.5pt solid #e2e8ef; border-left: 2.4pt solid #8fa9c2;
  border-radius: 2pt; margin: 5pt 0 7pt 0; padding: 4.5pt 7pt 5pt 7pt;
}
.hl.keep { break-inside: avoid; }
.hl pre, pre {
  margin: 0; font-family: "Consolas", "Microsoft YaHei", monospace;
  font-size: 8.4pt; line-height: 1.5; white-space: pre-wrap; word-break: break-word;
  color: #1f2733; tab-size: 4;
}
.doc { break-before: page; }
.dochead { margin: 0 0 10pt 0; border-bottom: 1.3pt solid #23486b; padding-bottom: 6pt; }
.doclabel {
  font-family: "Microsoft YaHei", sans-serif; font-size: 8.4pt;
  letter-spacing: 1.5pt; color: #5b7793; margin-bottom: 2.5pt;
}
h1.doctitle { font-size: 17.5pt; font-weight: 700; margin: 0; color: #10263d; line-height: 1.35; }
.docsrc {
  font-family: "Consolas", sans-serif; font-size: 7.6pt;
  color: #8a9bab; margin-top: 3.5pt;
}
h2 {
  font-size: 12.8pt; font-weight: 700; color: #16324f; margin: 12pt 0 6pt 0;
  padding: 0 0 3pt 7.5pt; border-left: 3.6pt solid #2f6391; line-height: 1.45;
  break-after: avoid;
}
h3 { font-size: 11pt; font-weight: 700; color: #204a72; margin: 9pt 0 4pt 0; break-after: avoid; }
h4 { font-size: 10.2pt; font-weight: 700; color: #2b5478; margin: 7pt 0 3pt 0; break-after: avoid; }
.chapter { break-before: page; height: 246mm; display: flex; align-items: center; }
.chinner { width: 100%; padding: 0 3mm; }
.chlabel {
  font-family: "Cambria", "Times New Roman", serif; font-size: 9.6pt; letter-spacing: 4pt;
  color: #8fa3b6; margin-bottom: 7pt;
}
h1.chtitle { font-size: 29pt; font-weight: 700; color: #0f2438; margin: 0 0 11pt 0; line-height: 1.3; letter-spacing: 1pt; }
.chrule { height: 1.5pt; width: 60mm; background: #2f6391; margin: 0 0 12pt 0; }
.chdesc { font-size: 10.8pt; color: #4b5d6e; line-height: 1.8; margin: 0 0 15pt 0; max-width: 148mm; }
.chlist { list-style: none; padding: 0; margin: 0; }
.chlist li { font-family: "Microsoft YaHei", sans-serif; font-size: 10.4pt;
             color: #274b6d; margin: 0 0 5.5pt 0; }
.chlist .cn { font-family: "Cambria", "Times New Roman", serif; font-size: 9.4pt;
              color: #8fa3b6; display: inline-block; width: 19pt; }
.pm { font-size: 1px; color: #ffffff; letter-spacing: 0; line-height: 0; }
"""


def pygments_css():
    return HtmlFormatter(style="friendly").get_style_defs(".hl")


DUPLEX_PAGE_CSS = """@page { size: A4; margin: 20mm 13mm 17mm 20mm; }
@page :left  { margin-left: 13mm; margin-right: 20mm; }
@page :right { margin-left: 20mm; margin-right: 13mm; }
.filler { break-before: page; height: 0; margin: 0; padding: 0; line-height: 0; }"""


def page_css(css_extra):
    base = BASE_CSS
    if MODE == "duplex":
        base = base.replace("@page { size: A4; margin: 20mm 17mm 17mm 17mm; }", DUPLEX_PAGE_CSS)
    return base + pygments_css() + css_extra


def page_html(css_extra, body):
    return ('<!DOCTYPE html><html lang="zh-CN"><head><meta charset="utf-8"><style>'
            + page_css(css_extra) + "</style></head><body>" + body + "</body></html>")


def render(pw, html_str, out_pdf):
    browser = pw.chromium.launch(channel="msedge", args=["--font-render-hinting=none"])
    page = browser.new_page()
    page.set_content(html_str, wait_until="load")
    page.emulate_media(media="print")
    page.pdf(path=str(out_pdf), format="A4", print_background=True, prefer_css_page_size=True,
             display_header_footer=False,
             margin={"top": "0", "bottom": "0", "left": "0", "right": "0"})
    browser.close()


def toc_html(entries, pages):
    rows = []
    for e in entries:
        pno = pages.get(e["marker"], "")
        rows.append('<div class="toce lv%d"><span class="tt">%s</span><span class="dots"></span>'
                    '<span class="pg">%s</span></div>' % (e["level"], html.escape(e["text"]), pno))
    css = """
    @page { size: A4; margin: 19mm 17mm 17mm 17mm; }
    body { font-family: "Microsoft YaHei", sans-serif; font-size: 10pt; }
    .toctitle { font-size: 23pt; font-weight: 700; color: #10263d; letter-spacing: 8pt;
                margin: 3mm 0 2.5mm 0; text-align: center; }
    .tocsub { text-align: center; color: #8496a8; font-size: 8.4pt; letter-spacing: 2.5pt;
              margin-bottom: 8mm; font-family: "Cambria", serif; }
    .toce { display: flex; align-items: baseline; line-height: 1.46; }
    .dots { flex: 1 1 auto; border-bottom: 0.8pt dotted #aebac6; margin: 0 5pt;
            transform: translateY(-2.2pt); }
    .pg { font-family: "Cambria", serif; color: #405464; font-size: 9.4pt; }
    .lv1 { font-size: 11pt; font-weight: 700; color: #12324e; margin: 8pt 0 2.5pt 0;
           break-after: avoid; }
    .lv1 .tt { letter-spacing: 0.4pt; }
    .lv2 { font-size: 9.8pt; color: #1f3d59; margin: 2.2pt 0; break-after: avoid; }
    .lv3 { font-size: 9pt; color: #4d6273; margin: 1pt 0 1pt 10pt; }
    .lv3 .pg { color: #6d7f8f; font-size: 8.6pt; }
    """
    body = '<div class="toctitle">目　录</div><div class="tocsub">CONTENTS</div>' + "".join(rows)
    return page_html(css, body)


def cover_html(stats, npages):
    today = datetime.date.today().strftime("%Y 年 %m 月 %d 日")
    css = """
    @page { size: A4; margin: 0; }
    body { margin: 0; font-family: "Microsoft YaHei", sans-serif; }
    .cover { width: 210mm; height: 297mm; padding: 30mm 22mm 22mm 22mm; position: relative; }
    .frame { position: absolute; top: 14mm; left: 14mm; right: 14mm; bottom: 14mm;
             border: 0.9pt solid #c3d0dc; }
    .kicker { font-family: "Cambria", serif; font-size: 9.4pt; letter-spacing: 5pt;
              color: #7f95a9; margin: 26mm 0 10mm 2mm; }
    .t1 { font-size: 42pt; font-weight: 700; color: #0d2135; letter-spacing: 3pt;
          line-height: 1.25; margin: 0 0 4mm 2mm; }
    .t2 { font-size: 15pt; color: #2f6391; letter-spacing: 2.6pt; margin: 0 0 3mm 2mm; font-weight: 500; }
    .rule { height: 2.2pt; width: 46mm; background: #2f6391; margin: 9mm 0 8mm 2mm; }
    .lead { font-family: "SimSun", serif; font-size: 11pt; color: #3c4f60;
            line-height: 2.0; margin: 0 0 0 2mm; max-width: 128mm; }
    .stats { position: absolute; left: 22mm; bottom: 50mm; }
    .stats .row { display: flex; gap: 12mm; }
    .stats .n { font-family: "Cambria", serif; font-size: 19pt; color: #1a3f60; font-weight: 700; }
    .stats .l { font-size: 8pt; color: #8496a8; letter-spacing: 1.6pt; margin-top: 1.5mm; }
    .foot { position: absolute; left: 22mm; right: 22mm; bottom: 28mm; display: flex;
            justify-content: space-between; font-size: 8.2pt; color: #7f95a9;
            font-family: "Consolas", sans-serif; }
    """
    body = ('<div class="cover"><div class="frame"></div>'
            '<div class="kicker">C++  ALGORITHM  NOTES</div>'
            '<div class="t1">%s</div><div class="t2">%s</div><div class="rule"></div>'
            '<div class="lead">把散落在各个目录里的 Markdown 笔记整理成一本可以直接摊在桌上、'
            '边写边翻的书：统一版式、代码高亮、目录页码、页脚编号，A4 单面打印即可装订。</div>'
            '<div class="stats"><div class="row">'
            '<div class="item"><div class="n">%d</div><div class="l">章　CHAPTERS</div></div>'
            '<div class="item"><div class="n">%d</div><div class="l">篇笔记　DOCS</div></div>'
            '<div class="item"><div class="n">%d</div><div class="l">代码块　SNIPPETS</div></div>'
            '<div class="item"><div class="n">%d</div><div class="l">页　PAGES</div></div>'
            '</div></div>'
            '<div class="foot"><span>%s · %s</span><span>共 %d 页　·　YG</span></div></div>'
            % (html.escape(BOOK_TITLE), html.escape(BOOK_SUB),
               stats["chapters"] + stats.get("appendix", 0), stats["docs"],
               stats["code_blocks"], npages,
               "A4 DUPLEX EDITION" if MODE == "duplex" else "A4 PRINT EDITION",
               today, npages))
    return page_html(css, body)


def colophon_html(stats, npages):
    today = datetime.date.today().strftime("%Y 年 %m 月 %d 日")
    css = """
    @page { size: A4; margin: 0; }
    body { margin: 0; font-family: "Microsoft YaHei", sans-serif; }
    .page { width: 210mm; height: 297mm; padding: 92mm 30mm 30mm 30mm; position: relative; }
    .mark { font-family: "Cambria", serif; font-size: 15pt; letter-spacing: 6pt; color: #9db0c2;
            text-align: center; margin-bottom: 8mm; }
    .end { font-size: 21pt; font-weight: 700; color: #10263d; letter-spacing: 9pt;
           text-align: center; margin-bottom: 4mm; }
    .rule { width: 26mm; height: 1.4pt; background: #2f6391; margin: 0 auto 11mm auto; }
    .meta { text-align: center; font-size: 9.6pt; color: #5c7080; letter-spacing: 1pt;
            line-height: 2.0; margin-bottom: 16mm; }
    .note { text-align: center; font-size: 8.6pt; color: #7f95a9; line-height: 2.0; }
    .date { position: absolute; left: 0; right: 0; bottom: 30mm; text-align: center;
            font-family: "Consolas", monospace; font-size: 8.4pt; color: #93a5b6; letter-spacing: 1pt; }
    """
    body = (
        '<div class="page"><div class="mark">· · ·</div><div class="end">本 册 完</div>'
        '<div class="rule"></div>'
        '<div class="meta">%s　·　%d 篇笔记　·　%d 段代码　·　共 %d 页</div>'
        '<div class="note">正文 宋体 10.4pt　·　标题 微软雅黑　·　代码 Consolas 8.4pt<br>'
        '排版流程 Markdown → HTML → PDF（markdown-it + Pygments + Chromium）</div>'
        '<div class="note" style="margin-top:6mm">%s</div>'
        '<div class="date">%s</div></div>'
        % (("%d 章 + 附录" % stats["chapters"]) if stats.get("appendix") else ("%d 章" % stats["chapters"]),
           stats["docs"], stats["code_blocks"], npages,
           ("打印建议：A4 双面、长边翻转（Flip on long edge）、缩放 100%%（勿选「适合页面」）；"
            "内边 20mm 已留装订位置，胶装或打孔都够。") if MODE == "duplex" else
           ("打印建议：A4 单面、缩放 100%%（勿选「适合页面」），左侧装订留 15mm 边距。"),
           today)
    )
    return page_html(css, body)


def render_body_pass(pw, chapters, fillers):
    html_str, toc_entries, stats = assemble_body(chapters, fillers)
    full = page_html("", html_str)
    (BUILD / "body_full.html").write_text(full, encoding="utf-8")
    render(pw, full, BUILD / "body.pdf")
    doc = fitz.open(str(BUILD / "body.pdf"))
    pages, blanks = {}, []
    for pno in range(len(doc)):
        text = doc[pno].get_text()
        if not text.strip():
            blanks.append(pno + 1)
        for m in re.finditer(r"\[\[\[(M\d+)\]\]\]", text):
            pages.setdefault(m.group(1), pno + 1)
    npages = len(doc)
    doc.close()
    return pages, npages, toc_entries, stats, blanks


def plan_recto_starts(pw, chapters):
    """Measure pagination and place blank pages so every chapter opens on a recto."""
    fillers = set()
    pages, npages, entries, stats, blanks = {}, 0, [], {}, []
    toc_pages, front = 0, 0
    for _ in range(4):
        pages, npages, entries, stats, blanks = render_body_pass(pw, chapters, fillers)
        render(pw, toc_html(entries, pages), BUILD / "toc.pdf")
        toc_pages = len(fitz.open(str(BUILD / "toc.pdf")))
        front = 1 + toc_pages + (1 if (1 + toc_pages) % 2 else 0)
        planned, extra = set(), 0
        for idx, ch in enumerate(chapters):
            p = pages.get(ch["marker"])
            if p is None:
                continue
            if (front + p + extra) % 2 == 0:      # lands on a verso -> push one page
                planned.add(idx)
                extra += 1
        if planned == fillers:
            break
        fillers = planned
    return pages, npages, entries, stats, blanks, fillers, toc_pages, front


def main():
    chapters = build_sections()
    with sync_playwright() as pw:
        if MODE == "duplex":
            pages, body_pages, toc_entries, stats, blanks, fillers, toc_pages, front = plan_recto_starts(pw, chapters)
            print("fillers before chapters:", sorted(i + 1 for i in fillers))
        else:
            pages, body_pages, toc_entries, stats, blanks = render_body_pass(pw, chapters, set())
            print("rendering toc ...")
            render(pw, toc_html(toc_entries, pages), BUILD / "toc.pdf")
            toc_pages = len(fitz.open(str(BUILD / "toc.pdf")))
            front = 1 + toc_pages

        front_blank = front - 1 - toc_pages
        print("chapters=%d docs=%d toc=%d(code %d) body=%d toc=%d front=%d"
              % (stats["chapters"] + stats.get("appendix", 0), stats["docs"], len(toc_entries),
                 stats["code_blocks"], body_pages, toc_pages, front))

        missing = [e for e in toc_entries if e["marker"] not in pages]
        if missing:
            print("MISSING markers:", len(missing))

        total_pages = 1 + toc_pages + front_blank + body_pages + 1
        if total_pages % 2:
            total_pages += 1
        print("rendering cover / colophon ...")
        render(pw, cover_html(stats, total_pages), BUILD / "cover.pdf")
        render(pw, colophon_html(stats, total_pages), BUILD / "colophon.pdf")

    merged = fitz.open()
    cover_doc = fitz.open(str(BUILD / "cover.pdf")); merged.insert_pdf(cover_doc)
    toc_doc = fitz.open(str(BUILD / "toc.pdf")); merged.insert_pdf(toc_doc)
    W, H = fitz.paper_size("a4")
    if front_blank:
        merged.new_page(-1, width=W, height=H)
    body_doc = fitz.open(str(BUILD / "body.pdf")); merged.insert_pdf(body_doc)
    colo_doc = fitz.open(str(BUILD / "colophon.pdf")); merged.insert_pdf(colo_doc)
    if len(merged) % 2:
        merged.new_page(-1, width=W, height=H)
    front = len(cover_doc) + len(toc_doc) + front_blank

    marker_pages = {}
    for pno in range(len(body_doc)):
        for m in re.finditer(r"\[\[\[(M\d+)\]\]\]", body_doc[pno].get_text()):
            marker_pages.setdefault(m.group(1), pno + 1)

    seqs = []
    for ch in chapters:
        seqs.append((marker_pages.get(ch["marker"], 10 ** 9), ch, None))
        for d in ch["docs"]:
            seqs.append((marker_pages.get(d["marker"], 10 ** 9), ch, d))
    seqs.sort(key=lambda x: x[0])

    def context_for(pno):
        cur = (None, None)
        for p, ch, d in seqs:
            if p <= pno:
                cur = (ch, d)
            else:
                break
        return cur

    font_file = r"C:\Windows\Fonts\msyh.ttc"
    font = fitz.Font(fontfile=font_file)
    W, H = fitz.paper_size("a4")
    MX = 48.2
    GRAY = (0.45, 0.50, 0.56)
    LIGHT = (0.64, 0.68, 0.72)
    RULE = (0.84, 0.88, 0.92)
    blank_set = set(blanks)
    for i in range(len(body_doc)):
        if (i + 1) in blank_set:          # inserted blank page: keep it clean
            continue
        page = merged[front + i]
        ch, d = context_for(i + 1)
        left = ("%s · %s" % (ch["head"], ch["title"])) if ch else ""
        right = d["title"] if d else ""
        num = str(i + 1)

        if MODE == "duplex":
            recto = (front + i + 1) % 2 == 1
            inner = 56.69 if recto else W - 56.69        # 20mm binding edge
            outer = W - 36.85 if recto else 36.85        # 13mm cut edge
            if left:
                if recto:
                    page.insert_text((inner, 44), left, fontname="Hea", fontfile=font_file,
                                     fontsize=7.5, color=GRAY)
                else:
                    lw = font.text_length(left, fontsize=7.5)
                    page.insert_text((inner - lw, 44), left, fontname="Hea", fontfile=font_file,
                                     fontsize=7.5, color=GRAY)
            if right:
                rw = font.text_length(right, fontsize=7.5)
                if recto:
                    page.insert_text((outer - rw, 44), right, fontname="Hea", fontfile=font_file,
                                     fontsize=7.5, color=GRAY)
                else:
                    page.insert_text((outer, 44), right, fontname="Hea", fontfile=font_file,
                                     fontsize=7.5, color=GRAY)
            page.draw_line(fitz.Point(min(inner, outer), 50), fitz.Point(max(inner, outer), 50),
                           color=RULE, width=0.5)

            name = BOOK_TITLE + " · 算法学习笔记"
            nw = font.text_length(name, fontsize=7.0)
            if recto:
                page.insert_text((inner, H - 30), name, fontname="Hea", fontfile=font_file,
                                 fontsize=7.0, color=LIGHT)
            else:
                page.insert_text((inner - nw, H - 30), name, fontname="Hea", fontfile=font_file,
                                 fontsize=7.0, color=LIGHT)
            tw = font.text_length(num, fontsize=8.6)
            if recto:
                page.insert_text((outer - tw, H - 30), num, fontname="Hea", fontfile=font_file,
                                 fontsize=8.6, color=(0.28, 0.34, 0.40))
            else:
                page.insert_text((outer, H - 30), num, fontname="Hea", fontfile=font_file,
                                 fontsize=8.6, color=(0.28, 0.34, 0.40))
        else:
            page.insert_text((MX, 44), left, fontname="Hea", fontfile=font_file, fontsize=7.5, color=GRAY)
            if right:
                rw = font.text_length(right, fontsize=7.5)
                page.insert_text((W - MX - rw, 44), right, fontname="Hea", fontfile=font_file,
                                 fontsize=7.5, color=GRAY)
            page.draw_line(fitz.Point(MX, 50), fitz.Point(W - MX, 50), color=RULE, width=0.5)

            page.insert_text((MX, H - 30), BOOK_TITLE + " · 算法学习笔记", fontname="Hea",
                             fontfile=font_file, fontsize=7.0, color=LIGHT)
            tw = font.text_length(num, fontsize=8.6)
            page.insert_text(((W - tw) / 2, H - 30), num, fontname="Hea", fontfile=font_file,
                             fontsize=8.6, color=(0.28, 0.34, 0.40))
            total = "共 %d 页" % len(body_doc)
            tw2 = font.text_length(total, fontsize=7.0)
            page.insert_text((W - MX - tw2, H - 30), total, fontname="Hea", fontfile=font_file,
                             fontsize=7.0, color=LIGHT)

    outline = [[1, BOOK_TITLE + " " + BOOK_SUB.replace(" · ", " "), 1]]
    for ch in chapters:
        outline.append([1, "%s %s" % (ch["head"], ch["title"]), front + marker_pages.get(ch["marker"], 1)])
        for d in ch["docs"]:
            outline.append([2, "%s %s" % (d["label"], d["title"]), front + marker_pages.get(d["marker"], 1)])
    merged.set_toc(outline)
    try:
        labels = []
        if len(toc_doc) > 0:
            labels.append({"startpage": 0, "prefix": "", "style": "r", "firstpagenum": 1})
        labels.append({"startpage": front, "prefix": "", "style": "D", "firstpagenum": 1})
        if len(colo_doc) > 0:
            labels.append({"startpage": front + len(body_doc), "prefix": "", "style": "", "firstpagenum": 0})
        merged.set_page_labels(labels)
    except Exception as exc:
        print("page labels skipped:", exc)
    merged.set_metadata({"title": BOOK_TITLE + " " + BOOK_SUB, "author": "YG",
                         "subject": "C++ 算法学习笔记合集（A4 打印版）",
                         "keywords": "算法, C++, LeetCode, 学习笔记, A4"})
    try:
        merged.subset_fonts()
    except Exception as exc:
        print("subset_fonts skipped:", exc)
    merged.save(str(OUT), garbage=4, deflate=True)
    merged.close()

    print("saved:", OUT)
    print("total pages: %d (cover 1 + toc %d + body %d)" % (body_pages + front, len(toc_doc), body_pages))
    print("size: %.2f MB" % (os.path.getsize(OUT) / 1024 / 1024))


if __name__ == "__main__":
    main()
