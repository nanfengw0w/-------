
import fitz, numpy as np

def scan(path, label):
    doc = fitz.open(path)
    rows = []
    for i in range(len(doc)):
        page = doc[i]
        text = page.get_text().strip()
        n_draw = len(page.get_drawings())
        pix = page.get_pixmap(dpi=60)
        arr = np.frombuffer(pix.samples, dtype=np.uint8).reshape(pix.height, pix.width, pix.n)[:, :, :3]
        h = arr.shape[0]
        # content band: skip header (top 8%) and footer (bottom 6%)
        band = arr[int(h * 0.09):int(h * 0.93)]
        ink = (band.min(axis=2) < 240).mean() * 100
        rows.append((i + 1, len(text), n_draw, round(ink, 2), text[:26].replace("\n", " ")))
    print("=== %s | %d pages ===" % (label, len(doc)))
    empty_content = [r for r in rows if r[3] < 0.5]
    print("pages with almost no visible content (ink<0.5%%):")
    for r in empty_content:
        print("   p%-4d text=%-5d draws=%-4d ink=%.2f%% %s" % r[:5])
    print("pages with text but very little (<=40 chars):")
    for r in rows:
        if 0 < r[1] <= 40 and r[3] >= 0.5:
            print("   p%-4d text=%-5d ink=%.2f%% %s" % (r[0], r[1], r[3], r[4]))
    return rows

scan(r"D:\Study\新一代康复训练\新一代康复训练-学习笔记-A4双面装订版.pdf", "双面版")
print()
scan(r"D:\Study\新一代康复训练\新一代康复训练-学习笔记-A4打印版.pdf", "单面版")
