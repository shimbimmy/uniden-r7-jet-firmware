# road_volcano.py: the 'volcano' roadside set as simple shapes, from a design kit (props.py). road_gen.py runs it. the steam and what drifts in the lava pool is drawn by road_volcano.c, embers and the beacon's lamp blink with when()
def vent(c,t): c.poly([(-.32,0),(-.14,.22),(.12,.24),(.32,0)],ROCKD); c.poly([(-.32,0),(-.14,.22),(-.06,.22),(-.12,0)],ROCK); c.ell(0,.22,.12,.03,LAVA)
def charred(c,t):          # a branch: one bent shape, thick at the trunk, thin at its end
    for y,x,z in((.35,-.26,.62),(.45,.24,.70),(.6,-.18,.86),(.68,.16,.92)): c.poly([(0,y-.02),(x*.6,y+.09),(x,z),(0,y+.03)],CRUST)
    c.poly([(-.05,0),(.05,0),(.02,.7),(-.02,.95)],BLK); c.line([(-.03,0),(-.015,.8)],CRUST,.02)
    for i,(x,y) in enumerate(((-.02,.2),(.0,.34),(-.01,.5))): c.rect(x,y,x+.02,y+.03,LAVA); c.when(i); c.rect(x,y,x+.02,y+.03,LAVB)
def spikes(c,t):
    for x,h,w in((-.42,.62,.15),(.36,.70,.16),(-.12,1,.17),(.12,.80,.14),(.62,.36,.12)): c.poly([(x-w,0),(x+w,0),(x+w*.25,h)],OBS); c.poly([(x-w,0),(x,0),(x+w*.25,h)],OBSL)
    c.poly([(-.19,.4),(-.14,.4),(-.10,.8)],WHT)          # one glint, on the tallest
    c.rect(-.55,0,.72,.03,LAVA)
def pool(c,t): c.ell(0,.42,1.7,.42,CRUST); c.ell(0,.42,1.45,.32,LAVA)
def beacon(c,t):
    for s in(-1,1): c.line([(s*.24,0),(s*.03,.72)],YEL if s<0 else STL,.04)
    c.rect(-.18,.185,.18,.215,STL); c.rect(-.12,.70,.12,.76,STL); c.rect(-.09,.76,.09,.94,RED)
    for q in(1,3): c.when(q); c.rect(-.09,.76,.09,.94,CRUST)          # dark while the lamp's glow is off
    c.rect(-.12,.94,.12,1,STLL); c.poly([(-.20,.30),(.20,.30),(0,.58)],YEL); c.rect(-.015,.335,.015,.49,BLK)

ob('steam vent',vent,.42,1.05,LIVE|SNOWLESS,((0,.22,.22,'LAVA',2),)); ob('charred tree',charred,.34,1.0,0,((0,.3,.16,'LAVA',0),)); ob('obsidian',spikes,.8,.75,0,((0,.02,.5,'LAVA',2),)); ob('lava pool',pool,1.8,.24,LIVE|SNOWLESS|NOSHADE|WIDE,((0,.42,1.8,'LAVA',2),)); ob('warning beacon',beacon,.28,.7,0,((0,.85,.34,'RED',1),))
SETS['volcano']=['steam vent','charred tree','obsidian','lava pool','warning beacon']
