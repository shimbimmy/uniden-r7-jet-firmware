# road_mountains.py: the 'mountains' roadside set as simple shapes, from a design kit (props.py). road_gen.py runs it. t: the moment the still picture shows; what moves is drawn by road_mountains.c
# largest size on the screen before a thing leaves it at the side (rows): turbine 45, lookout 35, pines 32 and 20, cabin 15, deer 10, boulders 8. so no more detail than that shows
def boulder(c,t):
    c.poly([(-.75,0),(-.62,.5),(-.25,.95),(.2,.9),(.6,.55),(.78,0)],ROCK); c.poly([(-.75,0),(-.62,.5),(-.25,.95),(-.05,.6),(-.3,0)],ROCKL); c.poly([(.36,.45),(.2,.9),(.6,.55),(.78,0)],ROCKD)
    c.poly([(.62,0),(.72,.32),(.98,.28),(1.05,0)],ROCKL)
def cabin(c,t):
    c.rect(-.72,0,.10,.50,WOODL); c.poly([(.10,0),(.10,.52),(.36,.88),(.62,.52),(.62,0)],WOOD)
    for y in(.06,.26,.42): c.rect(-.72,y,.62,y+.05,TRK)
    c.poly([(-.82,.48),(.12,.48),(.38,.92),(-.56,.92)],ROOF); c.poly([(-.82,.48),(-.74,.48),(-.48,.92),(-.56,.92)],GRY); c.poly([(.12,.48),(.38,.92),(.38,.80),(.20,.46)],GRY); c.poly([(.38,.92),(.74,.46),(.66,.42),(.38,.80)],GRY)
    c.rect(-.34,.74,-.20,1,ROCKL); c.rect(-.58,.18,-.36,.38,WIN); c.rect(-.20,.18,.0,.38,WIN); c.rect(.28,0,.46,.34,TRK)
def lookout(c,t):
    w=lambda y:.23-.10*y/.66
    for y in(.24,.45): c.rect(-w(y),y-.01,w(y),y+.01,WOODL)          # no cross braces: at this size they are only specks, in snow white ones
    for s in(-1,1): c.line([(s*.23,0),(s*.13,.66)],WOODL if s<0 else WOOD,.03)
    c.rect(-.24,.655,.24,.69,WOODL); c.rect(-.17,.69,.17,.86,WOOD); c.rect(-.15,.74,.15,.83,WIN)
    for x in(-.06,.045): c.rect(x,.74,x+.012,.83,TRK)
    c.poly([(-.26,.86),(.26,.86),(0,1)],ROOF); c.poly([(-.26,.86),(-.06,.86),(0,1)],GRY)
def tree(c,t):          # both pines of this set: the same shapes, another height
    c.rect(-.03,0,.03,.12,TRK)
    for i in range(5): y=.09+i*.165; w=.29*(1-i/5.4); b=min(1,y+.28); c.poly([(-w,y),(w*.2,y-.01),(0,b)],PINL); c.poly([(w,y),(w*.2,y-.01),(0,b)],PIND)
    c.poly([(-.07,.10),(.07,.10),(0,1)],PIN)
def turbine(c,t): c.poly([(-.022,0),(.022,0),(.012,.70),(-.012,.70)],CONCL)
def deer(c,t):
    for x,k in((-.12,DEER),(-.05,TRK),(.32,TRK),(.38,DEER)): c.rect(x-.025,0,x+.025,.5,k)
    c.ell(.12,.52,.32,.14,DEER); c.ell(.10,.47,.24,.07,DEERL); c.poly([(.42,.58),(.50,.62),(.46,.48)],WHT)
ob('log cabin',cabin,.86,.85,WIDE,((-.3,.28,.30,'WIN',2),),0); ob('boulders',boulder,1.1,.38,WIDE,(),0); ob('fire lookout',lookout,.3,1.7,0,((0,.78,.16,'WIN',0),),0); ob('pine3',tree,.36,1.4,0,(),0); ob('deer',deer,.62,.46,LIVE,(),0); ob('wind turbine',turbine,.34,2.2,LIVE,((0,.735,.07,'RED',1),),0); ob('pine2',tree,.36,.9,0,(),0)
SETS['mountains']=['pine1','log cabin','boulders','fire lookout','pine3','deer','wind turbine','pine2']
