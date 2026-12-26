# road_city.py: the 'city' roadside set as simple shapes, from a design kit (props.py). road_gen.py runs it. t: the moment the still picture shows; what moves is drawn by road_city.c
def lamp(c,t):
    c.poly([(-.025,0),(.02,0),(.008,.975),(-.01,.975)],STLL); c.rect(-.20,.965,0,.98,STLL); c.rect(-.30,.955,-.17,.985,STL); c.rect(-.285,.935,-.185,.957,WIN)
def tank(c,t):
    for x in(-.26,-.09,.09,.26): c.rect(x-.013,0,x+.013,.56,STLL if x<0 else STL)
    c.line([(-.26,.08),(.09,.5)],STL,.012); c.line([(.26,.08),(-.09,.5)],STL,.012); c.rect(-.27,.27,.27,.286,STLL)
    c.rect(-.33,.55,.33,.84,WOOD); c.rect(-.33,.55,-.12,.84,WOODL); c.rect(.18,.55,.33,.84,TRK)
    for y in(.63,.74): c.rect(-.33,y,.33,y+.012,TRK)
    c.poly([(-.37,.84),(.37,.84),(0,1)],ROOF); c.poly([(-.37,.84),(-.08,.84),(0,1)],GRY)
def board(c,t):          # a sunset over hills and a white jet, no words. the first two shapes (10 bytes) are the legs, road_city.c counts on it
    for x in(-.42,.42): c.rect(x-.025,0,x+.025,.36,STL)
    c.rect(-.80,.34,.80,1,STLL); c.rect(-.75,.375,.75,.965,OBS); c.ell(-.42,.70,.17,.15,NEO3)
    c.poly([(-.75,.375),(.75,.375),(.75,.58),(.36,.62),(-.2,.52),(-.75,.62)],LAVA)
    c.poly([(-.06,.79),(.12,.74),(.60,.77),(.62,.84),(.10,.83)],WHT); c.poly([(.46,.83),(.62,.83),(.70,.94),(.62,.94)],WHT); c.poly([(.18,.77),(.34,.77),(.50,.65),(.40,.65)],WHT)
def crane(c,t):
    for s in(-1,1): c.rect(s*.035-.008,0,s*.035+.008,.86,YEL)
    for i in range(8): c.line([(-.035,i*.107),(.035,(i+1)*.107)] if i%2 else [(.035,i*.107),(-.035,(i+1)*.107)],YEL,.009)
    c.rect(-.06,.79,.0,.86,WIN); c.rect(-.62,.87,.26,.89,YEL); c.line([(0,1),(-.58,.90)],STLL,.016); c.line([(0,1),(.24,.89)],STLL,.016); c.rect(-.008,.88,.008,1,STLL); c.rect(.17,.80,.27,.88,CONC)          # its load: road_city.c
def road(c,t):          # the first two shapes (10 bytes) are the pole and its arm, road_city.c counts on it
    c.rect(.50,0,.55,.92,STLL); c.rect(.3,.76,.52,.79,STLL)
    c.rect(-.755,.52,.365,1,WHT); c.rect(-.695,.555,.305,.965,SGN)
    c.rect(-.60,.81,-.12,.87,WHT); c.rect(-.60,.65,-.28,.71,WHT); c.rect(.07,.60,.14,.80,WHT); c.poly([(-.04,.77),(.25,.77),(.105,.93)],WHT)
ob('streetlight',lamp,.34,1.5,0,((-.235,.945,.17,'LAVB',2),)); ob('water tower',tank,.4,1.5); ob('billboard',board,.84,1.0,LIVE|KEEP,tol=0); ob('crane',crane,.66,2.3,LIVE,((0,.99,.07,'RED',1),)); ob('highway sign',road,.76,1.15,LIVE|KEEP,tol=0)
SETS['city']=['streetlight','water tower','billboard','streetlight','crane','highway sign']
