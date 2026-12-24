import csv
import math
import statistics

rows = {}
with open("results/pingpong.csv") as f:
    for r in csv.reader(f):
        if r[0] != "doubles":
            rows.setdefault(int(r[1]), []).append(float(r[2]))
points = sorted((b, statistics.median(t)) for b, t in rows.items())

W, H, L, R, T, B = 720, 440, 80, 30, 40, 60
x0, x1 = math.log10(points[0][0]), math.log10(points[-1][0])
y0 = math.floor(math.log10(min(t for _, t in points)))
y1 = math.ceil(math.log10(max(t for _, t in points)))


def x(v):
    return L + (math.log10(v) - x0) / (x1 - x0) * (W - L - R)


def y(v):
    return H - B - (math.log10(v) - y0) / (y1 - y0) * (H - T - B)


latency = points[0][1]
bandwidth = points[-1][0] / points[-1][1]
split = latency * bandwidth

out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{W}" height="{H}" font-family="sans-serif" font-size="13">',
       f'<rect width="{W}" height="{H}" fill="white"/>',
       f'<rect x="{L}" y="{T}" width="{x(split) - L}" height="{H - T - B}" fill="#e8f0ff"/>',
       f'<rect x="{x(split)}" y="{T}" width="{W - R - x(split)}" height="{H - T - B}" fill="#fff0e0"/>',
       f'<text x="{(L + x(split)) / 2}" y="{T + 20}" text-anchor="middle">latency-dominated</text>',
       f'<text x="{(x(split) + W - R) / 2}" y="{T + 20}" text-anchor="middle">bandwidth-dominated</text>']
for e in range(y0, y1 + 1):
    out.append(f'<line x1="{L}" y1="{y(10 ** e)}" x2="{W - R}" y2="{y(10 ** e)}" stroke="#ccc"/>')
    out.append(f'<text x="{L - 8}" y="{y(10 ** e) + 4}" text-anchor="end">{10 ** e:g}</text>')
line = " ".join(f"{x(b)},{y(t)}" for b, t in points)
out.append(f'<polyline points="{line}" fill="none" stroke="#1f4fbf" stroke-width="2"/>')
for b, t in points:
    out.append(f'<circle cx="{x(b)}" cy="{y(t)}" r="4" fill="#1f4fbf"/>')
    out.append(f'<text x="{x(b)}" y="{H - B + 18}" text-anchor="middle">{b} B</text>')
    out.append(f'<text x="{x(b) - 6}" y="{y(t) - 8}" text-anchor="end">{t:g}</text>')
out.append(f'<text x="{(L + W - R) / 2}" y="{H - 15}" text-anchor="middle">message size (log scale)</text>')
out.append(f'<text x="18" y="{H / 2}" text-anchor="middle" transform="rotate(-90 18 {H / 2})">round-trip time, us (log scale)</text>')
out.append("</svg>")
open("results/pingpong.svg", "w").write("\n".join(out))
print(f"latency ~{latency} us, bandwidth ~{bandwidth / 1000:.1f} GB/s each way x2, crossover ~{split:.0f} bytes")
