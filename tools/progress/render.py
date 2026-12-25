#!/usr/bin/env python3
"""Render the status page from a progress report.

    render.py report.json site-dir commit

site-dir/history.json keeps one point per commit; it is what the chart draws.
The report holds only names, sizes and counts.
"""

import datetime
import html
import json
import sys
from pathlib import Path

REPO = "https://github.com/frioux/grandia2-decomp"


def pct(a, b):
    return 100 * a / b if b else 0.0


def chart(history):
    points = [h for h in history if h["code"]]
    if len(points) < 2:
        return '<p class="dim">The chart appears once two commits have been measured.</p>'
    w, h, left, bottom = 800, 240, 52, 24
    top = max(max(pct(p["matched_code"], p["code"]) for p in points) * 1.15, 1)
    step = (w - left - 10) / (len(points) - 1)
    xy = [(left + i * step, h - bottom - pct(p["matched_code"], p["code"]) / top * (h - bottom - 10))
          for i, p in enumerate(points)]
    grid = "".join(
        f'<line x1="{left}" x2="{w - 10}" y1="{y:.1f}" y2="{y:.1f}" class="g"/>'
        f'<text x="{left - 6}" y="{y + 4:.1f}" text-anchor="end">{top * i / 4:.2f}%</text>'
        for i in range(5) for y in [h - bottom - i / 4 * (h - bottom - 10)])
    dots = "".join(
        f'<a href="{REPO}/commit/{p["commit"]}"><circle cx="{x:.1f}" cy="{y:.1f}" r="3.5">'
        f'<title>{p["date"][:16]} {p["commit"][:7]}: {pct(p["matched_code"], p["code"]):.2f}%, '
        f'{p["matched_functions"]} functions</title></circle></a>'
        for p, (x, y) in zip(points, xy))
    line = " ".join(f"{x:.1f},{y:.1f}" for x, y in xy)
    return (f'<svg viewBox="0 0 {w} {h}">{grid}<polyline points="{line}"/>{dots}'
            f'<text x="{left}" y="{h - 6}">{points[0]["date"][:10]}</text>'
            f'<text x="{w - 10}" y="{h - 6}" text-anchor="end">{points[-1]["date"][:10]}</text></svg>')


def bar(name, b):
    if not b["code"]:
        return f'<div class="bar"><div class="row"><span>{name}</span><span class="dim">not yet measured</span></div><div class="track"></div></div>'
    share = pct(b["matched_code"], b["code"])
    return (f'<div class="bar"><div class="row"><span>{name} <span class="dim">{share:.2f}%</span></span>'
            f'<span class="dim">{b["matched_code"]:,} / {b["code"]:,} code bytes · '
            f'{b["matched_functions"]:,} / {b["functions"]:,} functions</span></div>'
            f'<div class="track"><div class="fill" style="width:{share:.2f}%"></div></div></div>')


PAGE = """<!doctype html>
<html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>Grandia II Decompilation Progress</title>
<style>
body{{margin:0;background:#0e1116;color:#e6edf3;font:15px/1.5 -apple-system,BlinkMacSystemFont,"Segoe UI",Roboto,sans-serif}}
main{{max-width:900px;margin:0 auto;padding:24px 16px 64px}}
a{{color:#58a6ff}}h1{{font-size:1.4rem;margin:0 0 4px}}
h2{{font-size:1rem;margin:32px 0 12px;color:#8b949e;text-transform:uppercase;letter-spacing:.06em}}
.dim{{color:#8b949e}}.big{{font-size:3.2rem;font-weight:700;line-height:1.1}}
.bar{{margin-bottom:14px}}.row{{display:flex;justify-content:space-between;gap:12px;flex-wrap:wrap;font-size:.9rem}}
.track{{height:10px;background:#262d36;border-radius:5px;overflow:hidden;margin-top:4px}}
.fill{{height:100%;background:#3fb950}}
ul{{list-style:none;padding:0}}li{{margin:4px 0}}
svg{{width:100%;height:auto}}svg text{{fill:#8b949e;font-size:11px}}svg .g{{stroke:#262d36}}
polyline{{fill:none;stroke:#3fb950;stroke-width:2}}circle{{fill:#3fb950}}
</style></head><body><main>
<h1>Grandia II Decompilation Progress</h1>
<div class="dim">Grandia II (USA, PlayStation 2, SLUS_201.94) · <a href="{repo}">source</a> ·
commit <a href="{repo}/commit/{commit}">{short}</a> · {date}</div>
<p class="big">{overall}</p>
<div class="dim">{summary}</div>
<h2>Bootstrap milestones</h2><ul>{milestones}</ul>
<h2>Binaries</h2>{bars}
<h2>History</h2>{chart}
</main></body></html>
"""


def main():
    report_path, site, commit = sys.argv[1], Path(sys.argv[2]), sys.argv[3]
    report = json.loads(Path(report_path).read_text())
    now = datetime.datetime.now(datetime.timezone.utc)
    total = {k: sum(b[k] for b in report["binaries"])
             for k in ("functions", "matched_functions", "code", "matched_code")}
    history_path = site / "history.json"
    history = json.loads(history_path.read_text()) if history_path.exists() else []
    history = [h for h in history if h["commit"] != commit]
    history.append({"commit": commit, "date": now.strftime("%Y-%m-%dT%H:%M:%SZ"), **total})
    site.mkdir(parents=True, exist_ok=True)
    history_path.write_text(json.dumps(history, indent=1) + "\n")
    if total["code"]:
        overall = f"{pct(total['matched_code'], total['code']):.2f}%"
        summary = (f"of code bytes matched in C: {total['matched_code']:,} / {total['code']:,} bytes, "
                   f"{total['matched_functions']:,} / {total['functions']:,} functions. "
                   "Totals include library code linked into the game.")
    else:
        overall = "Bootstrapping"
        summary = "Code has not been measured yet."
    milestones = "".join(
        f'<li>{"✅" if m["done"] else "⬜"} {html.escape(m["name"])}</li>' for m in report["milestones"])
    (site / "index.html").write_text(PAGE.format(
        repo=REPO, commit=commit, short=commit[:7], date=now.strftime("%Y-%m-%d %H:%M UTC"),
        overall=overall, summary=summary, milestones=milestones,
        bars="".join(bar(html.escape(b["name"]), b) for b in report["binaries"]),
        chart=chart(history)))
    (site / "progress.json").write_text(json.dumps(report, indent=1) + "\n")
    (site / ".nojekyll").touch()
    print(f"rendered {site}: {overall}")


if __name__ == "__main__":
    main()
