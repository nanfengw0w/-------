
import fitz, numpy as np, re
path = r"D:\Study\新一代康复训练\新一代康复训练-学习笔记-A4双面装订版.pdf"
doc = fitz.open(path)
rows = []
for i in range(len(doc)):
    page = doc[i]
    text = page.get_text()
    pix = page.get_pixmap(dpi=60)
    arr = np.frombuffer(pix.samples, dtype=np.uint8).reshape(pix.height, pix.width, pix.n)[:, :, :3]
    h = arr.shape[0]
    band = arr[int(h * 0.09):int(h * 0.93)]
    ink = (band.min(axis=2) < 240).mean() * 100
    kind = "空白" if not text.strip() else ("章扉页" if re.search(r"C H A P T E R|A P P E N D I X", text) else "正文")
    rows.append((round(ink, 1), i + 1, kind, len(text)))
rows.sort()
print("最低墨迹的 16 页：")
for ink, p, kind, n in rows[:16]:
    print("   p%-4d %-6s ink=%5.1f%%  字符=%d" % (p, kind, ink, n))
print()
stats = {}
for ink, p, kind, n in rows:
    stats.setdefault(kind, []).append(ink)
for k, v in stats.items():
    print("%s: %d 页, 平均 ink %.1f%%, 最低 %.1f%%" % (k, len(v), sum(v) / len(v), min(v)))
