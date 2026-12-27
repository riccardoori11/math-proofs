"""Write the optional, fully offline worked example. All arithmetic is integer arithmetic."""
from itertools import permutations
from math import prod
from pathlib import Path

OUT=Path(__file__).resolve().parents[2]/'output'/'A334916-walkthrough.html'
orders=list(permutations((34,20,8)))
head="""<!doctype html>
<html lang="en"><head>
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<meta http-equiv="Content-Security-Policy" content="default-src 'none'; style-src 'unsafe-inline'; base-uri 'none'; form-action 'none'">
<title>One tail, six orders · OEIS A334916</title>
<style>
:root{color-scheme:light dark;--ink:light-dark(#142d3a,#e2f0f3);--sub:light-dark(#475c68,#b3c9cf);
--paper:light-dark(#fcfbf7,#10212b);--bg:light-dark(#fff,#152f3a);
--teal:light-dark(#006a5f,#62d9c0);--rust:light-dark(#a63819,#ffad8e);
--rule:color-mix(in srgb,var(--ink) 19%,transparent);--wash:color-mix(in srgb,var(--teal) 9%,var(--bg))}
*{box-sizing:border-box}
body{margin:0;background:var(--paper);color:var(--ink);font:16px/1.5 system-ui,sans-serif}
main{width:min(920px,94%);margin:0 auto;padding:24px 0}
header,footer,.split{display:flex;justify-content:space-between;align-items:baseline;gap:12px;flex-wrap:wrap}
header{color:var(--teal);font-weight:700;font-size:.75rem;letter-spacing:.13em;border-bottom:2px solid currentColor;padding-bottom:10px}
h1,h2{font-family:Georgia,serif;line-height:1.13;margin:0}
h1{font-size:clamp(2rem,4.7vw,3rem);margin:.55em 0 .18em}
h2{font-size:clamp(1.25rem,3vw,1.63rem)}
p{margin:0 0 .9rem}p,footer{color:var(--sub)}
fieldset{padding:0;margin:20px 0;border:0;min-width:0}legend{padding:0 0 9px;font-weight:650;font-size:.87rem}
.choices{display:grid;grid-template-columns:repeat(6,1fr);gap:7px}
label{display:flex;min-height:44px;align-items:center;justify-content:center;gap:6px;border-radius:6px;border:1px solid var(--rule);background:var(--bg);font-size:.91rem;white-space:nowrap;cursor:pointer}
input{accent-color:var(--teal);margin:0}
label:has(input:checked){color:var(--teal);border-color:var(--teal);background:var(--wash);font-weight:bold}
label:has(input:focus-visible){outline:2px solid;outline-offset:2px}
figure{margin:0;display:none;background:var(--bg);border:1px solid var(--rule);border-radius:12px;padding:clamp(14px,3vw,28px)}
figure,.choices{font-variant-numeric:tabular-nums}
.split{align-items:center}
.result{font-size:.9rem;font-weight:700}
.pass{color:var(--teal)}.fail{color:var(--rust)}
.read{display:grid;grid-template-columns:1fr 1fr;gap:18px;margin-top:12px;font-size:.92rem;color:var(--sub)}
.read b{color:var(--ink);font-weight:650}
table{width:100%;border-collapse:collapse;font-size:.98rem;margin:.9rem 0 1.4rem}
td,th{padding:6px 4px;text-align:right;border-bottom:1px solid var(--rule)}
th{font-weight:600}th:first-child{text-align:left;padding-left:0}thead{color:var(--sub);font-size:.86rem}
tr td:last-child{font-weight:700;color:var(--ink)}
h3{margin:0;font-size:1rem}
.test{display:grid;grid-template-columns:19% minmax(0,1.3fr) minmax(0,1fr) 12%;align-items:center;gap:10px;padding:9px 0;border-top:1px solid var(--rule);font-size:.91rem}
.test.head{color:var(--sub);font-size:.8rem;border-top:0;padding:7px 0}
.test span:last-child{text-align:right;font-weight:650}
.explain{color:var(--sub);font-size:.9rem;margin:5px 0}
.chart{position:relative;height:5px;border-radius:3px;background:var(--rule)}
.band,.dot{display:block;position:absolute}
.band{height:5px;background:color-mix(in srgb,var(--teal) 55%,var(--bg));border-radius:3px}
.dot{width:12px;height:12px;border-radius:50%;background:currentColor;top:50%;transform:translate(-50%,-50%);box-shadow:0 0 0 2px var(--bg)}
.skip{color:var(--sub)}
figcaption{font-size:.94rem;margin-top:10px;font-weight:550}
footer{font-size:.82rem;margin-top:16px}
@media (max-width:845px){.choices{grid-template-columns:repeat(3,1fr)}
.test{grid-template-columns:1fr 2fr 24%}.test .chart,.test .barname{display:none}}
@media (max-width:610px){main{width:94%;padding-top:14px}.choices{grid-template-columns:repeat(2,1fr)}
.read{grid-template-columns:1fr;gap:3px;font-size:.83rem}header{font-size:.67rem}
table,thead{font-size:clamp(.71rem,2.85vw,.91rem)}td,th{padding:7px 2px}
.test{grid-template-columns:1fr auto;gap:2px}.test.head{display:none}
.test .range{grid-row:2;grid-column:1 / -1;font-size:.83rem}
.test span:last-child{grid-row:1;grid-column:2}.test span:first-child:before{content:'Prefix  ';color:var(--sub)}}
@media print{body{background:Canvas}main{padding-top:0}fieldset{display:none}figure{margin-top:22px}}
"""
def fmt(n):return format(n,',')
def path(ds):return ' → '.join(map(str,ds))
def panel(i,tail):
    digits=(5,)+tail
    v=f=0
    vs=[]; fs=[]; tests=[]; missed=None
    for j,x in enumerate(digits,1):
        v=v*38+x
        f=(f+x)*x
        vs.append(v);fs.append(f)
        rem=digits[j:]
        if not rem:continue
        P=prod(rem)
        lo,w,hi=f*P,v*38**len(rem),(f+37)*P
        pre=path(digits[:j])
        if missed is not None:
            tests.append(f'<div class="test skip"><span>{pre}</span><span class="range">Earlier prefix ruled out</span><span class="barname"></span><span>Skipped</span></div>')
            continue
        yes=lo<w<hi
        if not yes:missed=j
        tone='pass' if yes else 'fail'
        mode='Inside' if yes else 'Outside'
        # Axis per row with 8% margin on each side.
        a=min(lo,w);b=max(hi,w)
        def pos(y):return 8+84*(y-a)/(b-a)
        display=f'{fmt(lo)} &lt; <b>{fmt(w)}</b> &lt; {fmt(hi)}' if yes else f'<b>{fmt(w)}</b> &gt; {fmt(hi)}'
        if not yes:assert w>hi
        tests.append(f'''<div class="test"><span>{pre}</span><span class="range">{display}</span>
        <span class="chart" aria-hidden="true"><i class="band" style="left:{pos(lo):.2f}%;width:{pos(hi)-pos(lo):.2f}%"></i>
        <i class="dot {tone}" style="left:{pos(w):.2f}%"></i></span><span class="{tone}">{mode}</span></div>''')
    assert (missed is None)==(v==f)==(i==0)
    if i==0:
        outcome='Equal at 324,224'
        why='All three prefixes pass. On the final digit, the two readings agree exactly.'
    elif missed==2:
        outcome=f'Ruled out at digit {missed}'
        why=f'The prefix {path(digits[:missed])} already fails. Neither ordering of the last two digits can work.'
    else:
        outcome='Ruled out at digit 3'
        why='The first two digits pass. Taking 8 next puts the required value above the upper limit.'
    tone='pass' if v==f else 'fail'
    def cells(a,tag):return ''.join(f'<{tag}>{fmt(n)}</{tag}>' for n in a)
    return f"""<figure class="option{i}" aria-label="Digits {path(digits)}">
    <div class="split"><h2>{path(digits)}</h2><span class="result {tone}">{outcome}</span></div>
    <div class="read"><span><b>Position</b> &nbsp; Multiply by 38, then add the digit.</span><span><b>Fold</b> &nbsp; Add the digit, then multiply by it.</span></div>
    <table aria-label="Both readings start at zero"><thead><tr><th>Next digit</th>{cells(digits,'th')}</tr></thead>
    <tbody><tr><th>Position</th>{cells(vs,'td')}</tr><tr><th>Fold</th>{cells(fs,'td')}</tr></tbody></table>
    <h3>Can the remaining digits still work?</h3>
    <p class="explain">With <i>m</i> digits left and their product <i>P</i>, multiply the position by 38<sup><i>m</i></sup>. That value must lie strictly between fold × <i>P</i> and (fold + 37) × <i>P</i>.</p>
    <div class="test head"><span>Prefix</span><span>Required value in bold</span><span class="barname">Allowed interval</span><span>Test</span></div>
    {''.join(tests)}
    <figcaption class="{tone}">{why}</figcaption></figure>"""

def render():
    css=''.join(f'main:has(#pick{i}:checked) .option{i}{{display:block}}\n' for i in range(6))
    choices=''.join(f'<label><input id="pick{i}" type="radio" name="tail" {"checked" if i==0 else ""}>{path(xs)}</label>\n' for i,xs in enumerate(orders))
    figures='\n'.join(panel(i,tail) for i,tail in enumerate(orders))
    return head+css+"""@supports not selector(main:has(input)){figure{display:block;margin-top:15px}fieldset{display:none}}
</style></head>
<body><main><header><span>A334916 &nbsp; / &nbsp; WORKED EXAMPLE</span><span>BASE 38</span></header>
<h1>One tail, six orders</h1>
<p>Keep 5 first. The other three digits always have product 5,440. Changing their order changes both readings. Start each reading at zero.</p>
<fieldset><legend>Order of the remaining digits</legend><div class="choices">"""+choices+"""</div></fieldset>
<section aria-label="Selected order" aria-live="polite">"""+figures+"""</section>
<footer><span>This example covers one multiset and one leading digit. The full proof checks every eligible tail.</span><span>27 December 2026</span></footer>
</main></body></html>
"""

if __name__=='__main__':
    OUT.parent.mkdir(exist_ok=True,parents=True)
    OUT.write_text(render(),encoding='utf-8')
    print(OUT.name)

