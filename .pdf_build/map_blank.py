
import fitz, re
p = r"D:\Study\新一代康复训练\新一代康复训练-学习笔记-A4双面装订版.pdf"
doc = fitz.open(p)
CH = re.compile(r"C\s*H\s*A\s*P\s*T\s*E\s*R\s*(\d+)|A\s*P\s*P\s*E\s*N\s*D\s*I\s*X")
blanks = [i for i in range(len(doc)) if not doc[i].get_text().strip()]
print("空白页 -> 后面的章")
for b in blanks:
    nxt = None
    for j in range(b + 1, min(b + 3, len(doc))):
        t = doc[j].get_text()
        m = CH.search(t)
        if m:
            title = ""
            for line in t.split("\n"):
                if line.strip() and "[" not in line and len(line.strip()) > 2:
                    title = line.strip()
                    break
            nxt = (j + 1, m.group(1) and ("第 %s 章" % m.group(1)) or "附录", title)
            break
    print("  p%-4d -> %s" % (b + 1, nxt))
