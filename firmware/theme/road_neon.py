# road_neon.py: the 'neon' roadside set as simple shapes, from a design kit (props.py). road_gen.py runs it. t: the moment the still picture shows; what moves is drawn by road_neon.c
def holo(c,t):          # what it shows and the scan line: rl_holo
    c.rect(-.12,0,.12,.10,STL); c.rect(-.05,.10,.05,.14,NEO2); c.line([(-.55,.34),(.55,.34),(.55,1),(-.55,1),(-.55,.34)],NEO2,.02)
def pylon(c,t):          # the six rings: rl_pylon
    c.poly([(-.13,0),(.13,0),(.05,.95),(0,1),(-.05,.95)],OBS); c.poly([(-.13,0),(-.05,0),(-.02,.95),(-.05,.95)],OBSL); c.ell(0,.98,.045,.03,WHT)
def charge(c,t):          # the car: rl_charge
    c.rect(.35,0,.42,.98,STLL); c.poly([(-.75,.90),(.50,.98),(.50,1),(-.75,.95)],WHT); c.line([(-.75,.90),(.44,.96)],NEO2,.02)
    c.rect(.12,0,.26,.46,OBS); c.rect(.14,.28,.24,.40,NEO3); c.when(2); c.rect(.14,.28,.24,.40,NEO1); c.line([(.12,.30),(-.02,.18),(-.14,.30)],NEO2,.016)
def drone(c,t): pass          # all of it bobs: rl_drone
def robot(c,t):   # boxy road worker with one wide eye, waving you through. the eye and the waving arm: rl_robot
    c.rect(-.20,0,-.04,.10,STL); c.rect(.04,0,.20,.10,STL); c.rect(-.16,.08,-.07,.34,STLL); c.rect(.07,.08,.16,.34,STL); c.poly([(-.24,.34),(.24,.34),(.30,.68),(-.30,.68)],YEL); c.poly([(-.24,.34),(-.10,.34),(-.12,.68),(-.30,.68)],NEO3); c.rect(-.26,.48,.26,.53,WHT)
    c.poly([(-.22,.71),(.22,.71),(.18,.94),(-.18,.94)],STLL);
    c.line([(-.28,.64),(-.38,.48),(-.34,.34)],STL,.06)
ob('holo billboard',holo,.6,1.25,LIVE|SNOWLESS|KEEP,((0,.02,.3,"NEO2",2),),t=60); ob('pylon',pylon,.18,1.2,LIVE,((0,.02,.2,"NEO1",2),)); ob('charging station',charge,.86,.85,LIVE|WIDE,((-.45,0,.2,"NEO2",2),)); ob('cargo drone',drone,.5,1.3,LIVE|SNOWLESS|NOSHADE|OVER,((0,.7,.16,'NEO1',0),)); ob('road robot',robot,.55,.72,LIVE,((.42,.95,.1,'NEO1',0),))
SETS['neon']=['pylon','holo billboard','cargo drone','charging station','road robot']
