# road_any.py: the 'any' roadside set as simple shapes, from a design kit (props.py). road_gen.py runs it. t: the moment the still picture shows; what moves is drawn by road_any.c
def pine(k):
    def f(c,t):
        r=np.random.RandomState(k); c.rect(-.025,0,.03,.2,TRK); n=5+k%2
        for i in range(n):
            y=.10+i*.86/n; w=(.25+.03*(k%3))*(1-i/(n+.35)); h=1.45/n*.86; b=min(1,y+h)
            c.poly([(-w,y),(w,y+.01),(0,b)],PIN); c.poly([(-w,y),(-w*.35,y-.012),(0,b)],PINL); c.poly([(w,y+.01),(w*.25,y),(0.01,b)],PIND)
    return f
def dead(char):
    a,b=(BLK,CRUST) if char else (TRK,TRKL)
    def f(c,t):
        c.poly([(-.05,0),(.05,0),(.02,.7),(-.02,.95)],a); c.line([(-.03,0),(-.015,.8)],b,.02)
        for y,x,z in((.35,-.26,.62),(.45,.24,.70),(.6,-.18,.86),(.68,.16,.92)): c.line([(0,y),(x*.6,y+.10),(x,z)],a,.028)
        if char: 
            for x,y in((-.02,.2),(.0,.34),(-.01,.5)): c.rect(x,y,x+.02,y+.03,LAVA if (t//4+int(y*10))%3 else LAVB)
    return f
def pine_any(c,t):          # the pine of the kit, light on the left, dark on the right, layer by layer. its middle colour has no good match by day (it comes out blue), so the middle is narrow
    c.rect(-.03,0,.03,.2,TRK); n=5
    for i in range(n): y=.10+i*.18; w=.29*(1-i/(n+.35)); b=min(1,y+.27); c.poly([(-w,y),(.02,y-.012),(.012,b)],PINL); c.poly([(w,y+.01),(.02,y-.012),(0,b)],PIND)
    c.poly([(0,.09),(.10,.10),(0,.95)],PIN)
def dead_any(c,t):          # a branch is one bent triangle
    c.poly([(-.05,0),(.05,0),(.02,.7),(-.02,.95)],TRK); c.line([(-.03,0),(-.015,.8)],TRKL,.02)
    for y,x,z in((.35,-.26,.62),(.45,.24,.70),(.6,-.18,.86),(.68,.16,.92)): c.poly([(0,y),(x*.6,y+.08),(x,z)],TRK)
def mast(c,t):          # the two red lamps blink in turn, 8 ticks each. the glow of the upper one is in the lamp list and has the same beat
    w=lambda y:.11*(1-y)+.012
    for s in(-1,1): c.line([(s*.27,0),(0,.78)],STL,.012)
    for i in range(5): a,b=.18*i,.18*(i+1); u=(-1)**i; c.line([(-u*w(a),a),(u*w(b),b)],STL,.016); c.rect(-w(b),b-.007,w(b),b+.007,STLL)
    for s in(1,-1): c.line([(s*w(0),0),(s*w(.98),.98)],STLL if s<0 else STL,.022)
    c.ell(-.055,.66,.05,.05,WHT); c.ell(-.045,.655,.035,.036,STL); c.ell(.06,.52,.042,.042,WHT)
    for n in range(4): c.when(n); c.rect(*((-.09,.44,-.066,.462) if n&1 else (-.012,.975,.012,1)),RED)
def dish(c,t):          # the foot. the bowl turns: road_any.c
    c.poly([(-.10,0),(.10,0),(.05,.42),(-.05,.42)],CONC); c.poly([(-.10,0),(-.04,0),(-.03,.42),(-.05,.42)],CONCL); c.rect(-.16,0,.18,.10,CONCL); c.rect(.08,.03,.12,.08,WIN)
def plane(c,t):   # an old twin-boom of no particular make, nose down in the dirt
    c.poly([(-.95,.0),(-.62,.0),(.35,.42),(.42,.62),(.22,.66),(-.80,.24)],CONC); c.poly([(-.95,.02),(-.80,.24),(.22,.66),(.24,.58),(-.72,.14)],CONCL); c.poly([(-.62,.24),(-.42,.33),(-.42,.50),(-.60,.38)],GLS)
    c.poly([(.12,.50),(.34,.52),(.52,1.0),(.38,.98)],SGN); c.poly([(.12,.50),(.18,.51),(.42,.98),(.38,.98)],STLL)
    c.poly([(-.35,.22),(-.05,.30),(.62,.02),(.50,0),(.28,.0)],STL); c.poly([(-.35,.22),(-.30,.26),(.55,.02),(.40,0)],CONCL)
    c.poly([(-1.05,0),(-.86,.12),(-.2,0)],ROCKD)
# KEEP: the light comes from the left on both sides of the road
ob('radio tower',mast,.32,2.1,KEEP,((0,.985,.10,'RED',1),),.05); ob('radar dish',dish,.55,1.15,LIVE|KEEP,((.10,.055,.10,'WIN',0),)); ob('pine1',pine_any,.36,1.15,KEEP,(),.03); ob('crashed plane',plane,1.1,.75,WIDE,(),.04); ob('dead tree',dead_any,.34,1.0,KEEP,(),.02)
SETS['any']=['radio tower','radar dish','pine1','dead tree','radio tower','radar dish','dead tree','crashed plane']
