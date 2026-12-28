"""Typeset the local research note with the system Pango/Cairo libraries."""
from pathlib import Path
import cairo,gi,csv,sys,os
from fast_run import read_report
from replay_lists import records
gi.require_version("Pango","1.0")
gi.require_version("PangoCairo","1.0")
from gi.repository import Pango as P,PangoCairo as PC
root=Path(__file__).resolve().parents[2]
dir=root/'baseless'/'pattern'
os.chdir(dir)
W,H=595,842
out=root/'output'/'pdf'/'A334916-base-38.pdf'
preview='--preview' in sys.argv
if preview:out=Path('/tmp/a334916-preview.pdf')
progress=read_report(dir/'compiled38.txt')
complete=set(progress)==set(range(137))
if not preview:
    if not complete: raise SystemExit('Incomplete Lean run. Final PDF withheld.')
    from verify_release import verify
    verify(dir/'compiled38.txt')
def measured_time(kind):
    p=dir/(kind+'-full.log')
    if p.exists():
        results=records(kind,p)
        if 38 in results:return format(float(results[38][0]['CPU']),',.2f')
    if preview:return '—'
    raise ValueError('Missing record for '+kind)
out.parent.mkdir(parents=True,exist_ok=True)
surf=cairo.PDFSurface(str(out),W,H)
surf.set_metadata(cairo.PDF_METADATA_TITLE,'The unique baseless number in base 38')
surf.set_metadata(cairo.PDF_METADATA_SUBJECT,'A computer-assisted proof for OEIS A334916, with a Lean-checked reduction')
surf.set_metadata(cairo.PDF_METADATA_KEYWORDS,'baseless numbers, A334916, number theory, Lean 4')
c=cairo.Context(surf)
ink='182C3B';green='006B63';slate='405869';line='BFCFCB'
roman='Liberation Serif';sans='Carlito';mono='Liberation Mono'
def color(s):c.set_source_rgb(*[int(s[i:i+2],16)/255 for i in [0,2,4]])
def rule(y,x=47,w=501,col=line,th=.7):
    color(col);c.rectangle(x,y,w,th);c.fill()
def put(x,y,text,size=13.0,f=roman,col=ink,w=501,align='LEFT',spacing=2.7):
    p=PC.create_layout(c);fd=P.FontDescription(f)
    fd.set_absolute_size(round(P.SCALE*size))
    p.set_font_description(fd)
    p.set_width(round(P.SCALE*w))
    p.set_alignment(getattr(P.Alignment,align))
    p.set_spacing(round(spacing*P.SCALE))
    p.set_markup(text,-1)
    color(col);c.move_to(x,y);PC.show_layout(c,p)
    return y+p.get_size()[1]/P.SCALE
def start(n,tag,title):
    global y
    surf.add_outline(cairo.PDF_OUTLINE_ROOT,title,'page='+str(n),cairo.PDFOutlineFlags.OPEN)
    put(47,30,'<b>NUMBER THEORY     /     A334916</b>',10.4,sans,green)
    put(47,30,'<b>'+tag+'</b>',10.4,sans,slate,align='RIGHT')
    rule(50,col=green,th=1.2)
    y=put(47,67,'<b>'+title+'</b>',27.5,roman)+13
    rule(789)
    put(47,798,'Research note    /    27 December 2026    /    AI-assisted research and writing',10,sans,slate)
    put(47,798,f'<b>{n}   /   5</b>',10,sans,green,align='RIGHT')
def p(text,space=9):
    global y
    y=put(47,y,text)+space
def eq(text):
    global y
    y=put(47,y,text,14.4,roman,green,align='CENTER')+10
def section(title):
    global y
    y=put(47,y+4,'<b>'+title+'</b>',15.2,sans,green)+5
def small(text):
    global y
    y=put(47,y,text,11.3,sans,slate)+6
def end():
    print('bottom',y)
    if y>=787:raise ValueError('Body crosses the footer')
    c.show_page()
start(1,'01    /    RESULT','The unique baseless number in base 38')
p('<b>Result.</b> Among integer bases from 2 through 38, precisely <b>6, 10 and 38</b> have a unique baseless number greater than one. In base <b>38</b> that number is <b>324224</b>. The uniqueness claim uses exhaustive computation.')
p('OEIS A334916 records the smallest example for each base and already gives 324224 for base 38. The question is whether any other number works in that base. A bound on the product of the digits lets us rule out every longer candidate by a finite search.')
section('Two ways to read the same digits')
p('In base <i>b</i>, read the digits from left to right. Start at zero and replace the running value <i>f</i> by (<i>f</i> + <i>x</i>)<i>x</i> at each digit <i>x</i>. The number is baseless if this fold agrees with its ordinary positional value. For the base-38 digits (5, 34, 20, 8), the two calculations are')
eq('5 · 38³ + 34 · 38² + 20 · 38 + 8 = 324224')
eq('0   →   25   →   2006   →   40520   →   324224.')
section('Bounding the difference')
p('All digits must be positive. A zero resets the fold. A suffix of length <i>m</i> after the last zero has fold below <i>b</i><sup>m+1</sup>, while the full number has at least <i>m</i> + 2 digits. The suffix estimate follows by induction from the first digit squared and (<i>b</i><sup>j+1</sup> − 1 + <i>b</i> − 1)(<i>b</i> − 1) &lt; <i>b</i><sup>j+2</sup> for <i>j</i> ≥ 1.')
p('A single digit <i>x</i> greater than one also fails, since <i>x</i>² &gt; <i>x</i>. Hence every solution has a leading digit and a nonempty string of positive digits after it. Call this string the tail.')
p('Put <i>c</i> = <i>b</i> − 1. Write <i>F</i>, <i>V</i> and <i>P</i> for the fold, ordinary value and product of a positive digit string. For the empty string <i>F</i> = <i>V</i> = 0 and <i>P</i> = 1. For every such string,')
eq('<i>F</i> − <i>V</i> &lt; <i>cP</i>.')
p('Indeed, prepending <i>x</i> to a string of length <i>m</i> adds <i>x</i>²<i>P</i> − <i>xb</i><sup>m</sup> to the difference. Since <i>P</i> ≤ <i>b</i><sup>m</sup> and (<i>x</i> − 1)(<i>c</i> − <i>x</i>) ≥ 0, the new difference is below (<i>x</i>² − <i>x</i> + <i>c</i>)<i>P</i> ≤ <i>cxP</i>. This proves the estimate by induction.')
section('The product cutoff')
p('Let <i>a</i> be the first digit of a solution. Apply the estimate to the remaining <i>m</i> digits. Equality for the entire string gives')
eq('<i>ab</i><sup>m</sup> = <i>a</i>²<i>P</i> + <i>F</i> − <i>V</i> &lt; (<i>a</i>² + <i>c</i>)<i>P</i> ≤ <i>abP</i>.')
p('Thus <b><i>b</i><sup>m</sup> &lt; <i>bP</i></b>. A 1 in the tail would give <i>P</i> ≤ <i>b</i><sup>m−1</sup>. Also <i>P</i> ≤ 37<sup>m</sup> in base 38. Since 38<sup>137</sup> ≥ 38 · 37<sup>137</sup> and (38/37)<sup>m</sup> increases, the entire numeral has at most <b>137 digits</b>.')
end()
start(2,'02    /    EXHAUSTION','From digit strings to multisets')
p('The product cutoff is independent of order. Removing a digit increases the ratio <i>P</i> / <i>b</i><sup>m</sup> because every digit is smaller than the base. Generate the tail digits in sorted order, stopping when the cutoff fails. The fold still depends on the order in which the digits occur.')
section('A necessary condition for each prefix')
p('Every nonempty remaining string has <i>F</i> − <i>V</i> &gt; 0. To see this, peel off its first digit <i>x</i>. If the remaining product is <i>p</i> and length is <i>k</i>, the cutoff gives <i>xp</i> &gt; <i>b</i><sup>k</sup>. Prepending <i>x</i> therefore increases the difference by <i>x</i>(<i>xp</i> − <i>b</i><sup>k</sup>) &gt; 0. Start with the empty difference zero.')
p('For a proposed prefix of value <i>v</i> and fold <i>f</i>, a completion with product <i>P</i> must satisfy <i>vb</i><sup>m</sup> + <i>V</i> = <i>fP</i> + <i>F</i>. The two bounds on the difference now give the strict test')
eq('<i>fP</i> &lt; <i>vb</i><sup>m</sup> &lt; (<i>f</i> + <i>c</i>)<i>P</i>.')
p('A failed test discards every ordering of those remaining digits. Passing it only allows the search to continue. Equality of the actual integers is checked at the end.')
p('The tail of 324224 has <i>P</i> = 34 · 20 · 8 = 5440. Leading digit 5 passes since 136000 &lt; 274360 &lt; 337280. Trying 20 next gives <i>v</i> = 210, <i>f</i> = 900 and <i>P</i> = 272. Then 210 · 38² = 303240 &gt; 254864 = 937 · 272. This rules out both orders of 34 and 8.')
section('Reference algorithm')
code="""visit(S, cap)                         # start with the empty S and cap 37
  if 38^|S| ≥ 38 product(S) : return
  for a from 1 to 37 : order(S, a, a²)
  for x from 2 through cap : visit(S plus one x, x)

order(S, v, f)
  if S is empty
    if v = f and v &gt; 1 : record v
    return
  if the strict prefix test fails : return
  for each distinct x in S
    order(S minus one x, 38v + x, (f + x)x)"""
rule(y,47,2,green,170)
y=put(60,y+2,code,10.15,mono,ink,w=488,spacing=2.3)+18
p('Each multiset occurs exactly once in the first traversal. For each ordering, choosing its first digit and removing one copy leaves an ordering of the smaller multiset. Induction therefore covers every permissible digit string, including repetitions.')
section('The arithmetic in the faster traversal')
p('Set <i>Q</i> = <i>b</i><sup>m</sup> / <i>P</i> and <i>H</i> = <i>vQ</i> − <i>f</i>. Initially <i>H</i> = <i>a</i>(<i>Q</i> − <i>a</i>). Choosing <i>x</i> sends <i>Q</i> to <i>Qx</i> / <i>b</i> and <i>H</i> to <i>x</i>(<i>H</i> − <i>x</i> + <i>Qx</i> / <i>b</i>). Test 0 &lt; <i>H</i> &lt; 37 for nonempty tails. The program encloses these values with scaled integers and switches to exact arithmetic when uncertainty grows.')
end()
start(3,'03    /    CROSS-CHECKS','Two traversals and a separate count')
p('Both single-threaded programs returned one decimal value, <b>324224</b>. They share the product argument. They enumerate in opposite orders, represent different ratios and use different tests to reject impossible continuations.')
cols=[(47,186,'LEFT'),(232,122,'RIGHT'),(355,98,'RIGHT'),(454,94,'RIGHT')]
for rownum,row in enumerate([
    ['Computation','States counted','CPU seconds','Only hit'],
    ['Descending / C++20','10,215,693,487',measured_time('cpp'),'324224'],
    ['Ascending / C23','10,215,693,491',measured_time('c'),'324224']]):
    rule(y)
    for (x,w,al),v in zip(cols,row):put(x,y+5,'<b>'+v+'</b>' if not rownum else v,11.7,sans,green if not rownum else ink,w,al)
    y+=24
rule(y);y+=6
small('Both counts refer to multisets. The descending count includes the empty root. The ascending count omits it and admits five boundary ties. CPU seconds exclude the scheduled cooldowns.')
section('A second arithmetic check')
p('The ascending traversal encloses <i>R</i> = <i>P</i> / 38<sup>m</sup>. Start at <i>r</i> = <i>U</i> = 2<sup>54</sup> and update <i>r</i> to ⌊<i>rx</i> / 38⌋. Then <i>r</i> ≤ <i>UR</i> &lt; <i>r</i> + 38. Each multiplication retains at most 37/38 of the previous error. Rounding adds less than one unit.')
p('After choosing <i>k</i> tail digits of product <i>p</i>, the remaining ratio is <i>R</i> · 38<sup>k</sup> / <i>p</i>. Thus, while digits remain, a candidate must satisfy')
eq('<i>f</i> · 38<sup>k</sup> <i>r</i> &lt; <i>vpU</i> &lt; (<i>f</i> + 37) · 38<sup>k</sup> (<i>r</i> + 38).')
p('After five tail digits the checker reconstructs the exact product and uses 1200-bit arithmetic. Even 44<sup>194</sup> fits. The accompanying method note derives the bucket tests and intermediate size limits.')
section('Why the counts reconcile')
p('Split the digit alphabet into two disjoint groups. Each multiset corresponds to one pair of half-multisets. At scale <i>U</i> = 2<sup>58</sup>, compute the lower estimates <i>r</i> and <i>s</i> for the two halves. Count pairs with 38(<i>r</i> + <i>e</i>)(<i>s</i> + <i>e</i>) &gt; <i>U</i>² first for <i>e</i> = 0, then for <i>e</i> = 38. Omitting the empty pair gives 10,215,693,486 definite tails and only five further possibilities.')
p('For each <i>k</i> from 1 to 5, take <i>k</i> copies of 19 together with the digit 2<sup>k</sup>. Their product is exactly 38<sup>k</sup> for a length of <i>k</i> + 1. These five equalities account for every ambiguous pair. All fail the strict product test.')
section('A check with deliberately incorrect input')
p('The compiled Lean checker accepts 324224 as the sole allowed value. Replacing it by 324225 in a temporary copy makes the checker reject as soon as four digits are allowed. With at most three digits, both versions pass. This tests that the known solution is reached.')
end()
start(4,'04    /    LEAN VERIFICATION','What the Lean proof establishes')
p('To settle the question we need to rule out uniqueness in every smaller base except 6 and 10, and to exclude a second example in base 38. The first step has a short proof. The second requires a large finite computation.')
section('Results checked directly by the kernel')
p('The proofs exclude all examples in bases 2 and 3. They verify uniqueness in 6 and 10 and exhibit two distinct examples in each other base from 4 through 37. The kernel also checks every one of the 177 values in the accompanying lists and their strict ordering.')
p('To check each minimum, write the number as <i>bv</i> + <i>x</i>, with last digit <i>x</i> and prefix fold <i>f</i>. The equality reduces to')
eq('<i>bv</i> = <i>x</i>(<i>f</i> + <i>x</i> − 1).')
p('The right side increases strictly for positive digits. For <i>f</i> &gt; 0 we need <i>x</i> ≤ ⌊<i>bv</i> / <i>f</i>⌋. The kernel checks 104,559 prefixes across bases 4–38. This proves every stated minimum and excludes a second example below 38<sup>4</sup> = 2085136 in base 38.')
section('The proof covering all lengths')
p('A section fixes the number <i>i</i> of copies of digit 37 in the tail. Within it, the number of copies of 36 runs from 0 to 136 − <i>i</i>. The remaining digits come from 2 to 35. Every sorted tail has exactly one such decomposition.')
p('The Lean checker uses the product ratio on page 3 at scale 2<sup>34</sup>. It filters the first digit pair with a table, refines the ratio for the next two choices and checks survivors with exact integer products. The proof follows a hypothetical second solution and shows that none of the filters can discard its path. It would force one section to return false.')
rule(y+1,47,2,green,48)
y=put(59,y+2,'<b>Fast38.exact_result</b> proves that if all 137 sections return true, then 324224 is the only solution in base 38 and 38 is the least further base with this property.',12.4,sans,green,w=482)+16
section('The computation behind the premise')
if complete:
    p(f'The compiled Lean program evaluated the same functions used in the proof. All <b>137 of 137</b> sections returned true, using {sum(progress.values()):,.1f} CPU seconds in total. This evaluation relies on the Lean compiler and runtime. The kernel checked the implication above and did not evaluate its full premise. No execution result was added as an axiom.')
else:
    p(f'Preview only. The compiled run has completed {len(progress)} of 137 sections. The final statement will report the outcome only after all 137 results and the source digest have been checked. The kernel checks the implication separately from the execution of the compiled program.')
small('<b>Review files.</b> Fast.lean defines the checker, FastProof.lean proves its correctness and Main38.lean runs it. The transcript is in compiled38.txt. PROOF_GUIDE.md maps the claims to the proofs.')
end()
start(5,'05    /    DATA','Complete lists summarized by base')
p('The smallest and second-smallest values witness nonuniqueness whenever both are present. All values are decimal. A blank indicates that the corresponding example does not exist.',space=5)
rows={}
csvpath=dir/'complete.csv'
if csvpath.exists():
    for row in csv.DictReader(csvpath.open()):rows[int(row['base'])]=list(map(int,row['all_decimal_values'].split()))
elif preview:
    from audit import read_list
    rows={2:[],3:[]}
    for path in dir.glob('*.log'):rows.update(read_list(path))
else:raise SystemExit('Run collect.py first')
def tableline(row,emph=False,header=False):
    global y
    if emph:
        color('E0F2ED');c.rectangle(47,y,501,14.4);c.fill()
    for (x,w),v in zip([(46,42),(89,58),(154,100),(263,120),(389,150)],row):
        put(x,y+1,('<b>'+v+'</b>' if emph or header else v),10.7 if header else 10.1,sans if header else mono,green if emph or header else ink,w,'RIGHT')
    y+=14.4
tableline(['Base','Count','Smallest','Second','Largest'],header=True)
rule(y,col=green);y+=1
for b in range(2,39):
    if b not in rows:
        if not preview:raise ValueError(b)
        tableline([str(b),'pending','','',''])
        continue
    a=rows[b]
    tableline([str(b),str(len(a)),str(a[0]) if a else '',str(a[1]) if len(a)>1 else '',str(a[-1]) if a else ''],len(a)==1)
    if b%5==0:rule(y)
rule(y);y+=10
c.tag_begin(cairo.TAG_LINK,"uri='https://oeis.org/A334916'")
small('<b>Source.</b> Matej Veselovac, OEIS A334916 (2020), oeis.org/A334916. The sequence records minima.')
c.tag_end(cairo.TAG_LINK)
c.tag_begin(cairo.TAG_LINK,"uri='https://math.stackexchange.com/q/3658214'")
small('<b>Earlier lists.</b> Vepir, “Does every number base have at least one ‘Baseless number’?”, Mathematics Stack Exchange (2020), math.stackexchange.com/q/3658214.')
c.tag_end(cairo.TAG_LINK)
small('<b>Data.</b> See complete.csv for all decimal values. The counts and maxima use exhaustive computation.')
end()
surf.finish()
