"""shotcmp.py A B [OUT] : compares the pictures build/run/A.*/shot*.png with those of B (the names of the folders of two exes, see
regress.py --shots) and prints the most different ones: mean difference, and the share of pixels more than 24 of 255 apart (N=.. in the
environment: how many lines). OUT: the worst six as OUT0.png .., A, B and four times the difference."""
import glob
import os
import sys

import numpy as np
from PIL import Image

os.chdir(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
a, b = sys.argv[1:3]
r = []
for p in sorted(glob.glob('build/run/%s.*/shot*.png' % a)):
    q = p.replace('run\\%s.' % a, 'run\\%s.' % b).replace('run/%s.' % a, 'run/%s.' % b)
    if not os.path.exists(q): print('missing', q); continue
    x, y = (np.asarray(Image.open(f).convert('RGB')).astype(int) for f in (p, q))
    if x.shape != y.shape: print('size', p, x.shape, y.shape); continue
    d = abs(x - y).max(axis=2)
    r.append((d.mean(), (d > 24).mean() * 100, p, q))
r.sort(reverse=True)
print(len(r), "pictures")
for m, n, p, q in r[:int(os.environ.get("N", 14))]: print('%7.3f mean %6.2f%% over 24  %s' % (m, n, os.path.relpath(p, 'build/run')))
if len(sys.argv) > 3:
    for i, (m, n, p, q) in enumerate(r[:6]):
        x, y = Image.open(p).convert('RGB'), Image.open(q).convert('RGB')
        d = np.clip(abs(np.asarray(x).astype(int) - np.asarray(y)) * 4, 0, 255).astype('uint8')
        s = Image.new('RGB', (x.width * 3, x.height))
        for k, im in enumerate((x, y, Image.fromarray(d))): s.paste(im, (k * x.width, 0))
        s.save('%s%d.png' % (sys.argv[3], i))
