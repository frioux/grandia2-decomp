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


def share(point, prefix):
    """Percent matched of a history point, or None if it wasn't measured."""
    code = point.get(prefix + "code")
    return pct(point[prefix + "matched_code"], code) if code else None


def chart(history):
    points = [h for h in history if h["code"]]
    if len(points) < 2:
        return '<p class="dim">The chart appears once two commits have been measured.</p>'
    w, h, left, bottom = 800, 240, 52, 24
    series = [("", "all", "all code"), ("game_", "game", "game code")]
    top = max(max(share(p, s) or 0 for p in points for s, _, _ in series) * 1.15, 1)
    step = (w - left - 10) / (len(points) - 1)

    def y_of(value):
        return h - bottom - value / top * (h - bottom - 10)

    grid = "".join(
        f'<line x1="{left}" x2="{w - 10}" y1="{y:.1f}" y2="{y:.1f}" class="g"/>'
        f'<text x="{left - 6}" y="{y + 4:.1f}" text-anchor="end">{top * i / 4:.2f}%</text>'
        for i in range(5) for y in [y_of(top * i / 4)])
    lines = ""
    for prefix, style, label in series:
        xy = [(left + i * step, y_of(value), p, value) for i, p in enumerate(points)
              if (value := share(p, prefix)) is not None]
        joined = " ".join(f"{x:.1f},{y:.1f}" for x, y, _, _ in xy)
        lines += f'<polyline class="{style}" points="{joined}"/>' + "".join(
            f'<a href="{REPO}/commit/{p["commit"]}"><circle class="{style}" cx="{x:.1f}" cy="{y:.1f}" r="3.5">'
            f'<title>{p["date"][:16]} {p["commit"][:7]}: {value:.2f}% of {label}, '
            f'{p[prefix + "matched_functions"]} functions</title></circle></a>'
            for x, y, p, value in xy)
    return (f'<div class="dim"><span class="key game"></span>game code '
            f'<span class="key all"></span>all code</div>'
            f'<svg viewBox="0 0 {w} {h}">{grid}{lines}'
            f'<text x="{left}" y="{h - 6}">{points[0]["date"][:10]}</text>'
            f'<text x="{w - 10}" y="{h - 6}" text-anchor="end">{points[-1]["date"][:10]}</text></svg>')


def cells(c):
    """Percent with a bar, bytes and functions of one set of counts."""
    if not c["code"]:
        return '<td class="dim">&ndash;</td>'
    done = pct(c["matched_code"], c["code"])
    return (f'<td>{done:.2f}%<div class="track"><div class="fill" style="width:{done:.2f}%"></div></div>'
            f'<div class="dim small">{c["matched_code"]:,} / {c["code"]:,} B<br>'
            f'{c["matched_functions"]:,} / {c["functions"]:,} fn</div></td>')


def module_row(found):
    """The battle modules: each different function once; with every copy."""
    if not found:
        return ""
    copies = {k: found["all_" + k] for k in ("functions", "matched_functions", "code", "matched_code")}
    return (f'<tr><th>BTL modules<div class="dim small">left: each function once<br>right: every copy<br>'
            f'not in the totals</div></th>{cells(found)}{cells(copies)}</tr>')


def table(binaries, modules=None):
    rows = "".join(f'<tr><th>{html.escape(b["name"])}</th>{cells(b["game"])}{cells(b)}</tr>' for b in binaries)
    rows += module_row(modules)
    return f'<table><tr><th>File</th><th>Game code</th><th>All code</th></tr>{rows}</table>'


def library_list(binaries):
    rows = "".join(
        f'<li>{html.escape(label)} <span class="dim">in {html.escape(b["name"])}: '
        f'{c["matched_functions"]:,} / {c["functions"]:,} functions, {c["code"]:,} bytes</span></li>'
        for b in binaries for label, c in sorted(b["libraries"].items()))
    return f"<ul>{rows}</ul>" if rows else '<p class="dim">None identified yet.</p>'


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
table{{width:100%;border-collapse:collapse;font-size:.9rem}}
th,td{{text-align:left;vertical-align:top;padding:8px 12px 8px 0;border-bottom:1px solid #262d36}}
td{{width:38%}}.small{{font-size:.8rem}}
.track{{height:10px;background:#262d36;border-radius:5px;overflow:hidden;margin-top:4px}}
.fill{{height:100%;background:#3fb950}}
ul{{list-style:none;padding:0}}li{{margin:4px 0}}
svg{{width:100%;height:auto}}svg text{{fill:#8b949e;font-size:11px}}svg .g{{stroke:#262d36}}
polyline{{fill:none;stroke-width:2}}polyline.game{{stroke:#3fb950}}polyline.all{{stroke:#58a6ff}}
circle.game{{fill:#3fb950}}circle.all{{fill:#58a6ff}}
.key{{display:inline-block;width:10px;height:10px;border-radius:5px;margin:0 6px 0 12px}}
.key.game{{background:#3fb950;margin-left:0}}.key.all{{background:#58a6ff}}
</style></head><body><main>
<h1>Grandia II Decompilation Progress</h1>
<div class="dim">Grandia II (USA, PlayStation 2, SLUS_201.94) · <a href="{repo}">source</a> ·
commit <a href="{repo}/commit/{commit}">{short}</a> · {date}</div>
<p class="big">{overall}</p>
<div class="dim">{summary}</div>
<h2>Bootstrap milestones</h2><ul>{milestones}</ul>
<h2>Files</h2>{files}
<h2>Library code</h2>{libraries}
<h2>History</h2>{chart}
</main></body></html>
"""


def main():
    report_path, site, commit = sys.argv[1], Path(sys.argv[2]), sys.argv[3]
    report = json.loads(Path(report_path).read_text())
    now = datetime.datetime.now(datetime.timezone.utc)
    keys = ("functions", "matched_functions", "code", "matched_code")
    total = {k: sum(b[k] for b in report["binaries"]) for k in keys}
    game = {k: sum(b["game"][k] for b in report["binaries"]) for k in keys}
    history_path = site / "history.json"
    history = json.loads(history_path.read_text()) if history_path.exists() else []
    history = [h for h in history if h["commit"] != commit]
    history.append({"commit": commit, "date": now.strftime("%Y-%m-%dT%H:%M:%SZ"), **total,
                    **{f"game_{k}": v for k, v in game.items()}})
    site.mkdir(parents=True, exist_ok=True)
    history_path.write_text(json.dumps(history, indent=1) + "\n")
    if total["code"]:
        overall = f"{pct(game['matched_code'], game['code']):.2f}%"
        summary = (f"of game code bytes matched in C: {game['matched_code']:,} / {game['code']:,} bytes, "
                   f"{game['matched_functions']:,} / {game['functions']:,} functions.<br>"
                   f"All code, libraries included: {pct(total['matched_code'], total['code']):.2f}% "
                   f"({total['matched_code']:,} / {total['code']:,} bytes, "
                   f"{total['matched_functions']:,} / {total['functions']:,} functions). "
                   "Library ranges are still being identified, so game code may include some.")
    else:
        overall = "Bootstrapping"
        summary = "Code has not been measured yet."
    milestones = "".join(
        f'<li>{"✅" if m["done"] else "⬜"} {html.escape(m["name"])}</li>' for m in report["milestones"])
    (site / "index.html").write_text(PAGE.format(
        repo=REPO, commit=commit, short=commit[:7], date=now.strftime("%Y-%m-%d %H:%M UTC"),
        overall=overall, summary=summary, milestones=milestones,
        files=table(report["binaries"], report.get("modules")), libraries=library_list(report["binaries"]),
        chart=chart(history)))
    (site / "progress.json").write_text(json.dumps(report, indent=1) + "\n")
    (site / ".nojekyll").touch()
    print(f"rendered {site}: {overall}")


if __name__ == "__main__":
    main()
