# train_gen.py OUT : writes train.h, the cars and engines of the night trains (approved mockup of Dec 25, 2026) as columns of 8 dots, 4 bits each, the roof in the lowest four.
# 0 nothing, 1-4 the car's colour from dark to light, 5-8 its second colour, 9 black, 10 and 11 a lit window, 12 the stripe, 13 white, 14 15 the glass of the cab. a car is a row of column numbers
import sys; from math import sin
def tone(s): return 4 if s>=1.18 else 3 if s>=.93 else 2 if s>=.7 else 1
def box(i,j):
    s=[1.35,1.15,1.03,.97,.9,.82,.72,.5][j]*(1.18 if 6<=i<9 else .6 if i==9 else 1 if i%3 else .8)*(.7 if i in(0,15) else 1)
    return (7 if i%5 else 6) if j==0 else 13 if (i,j) in((2,3),(3,3),(12,4)) else tone(s)
def two(i,j):
    if i>14: return 0
    if (i,j) in((7,1),(8,1),(4,5),(5,5)): return 13
    if j==7: return 9
    s=[1.5,1.05,.95,.45,1.2,.95,.82,.62][j]*(1.12 if i%3==0 else .9); return tone(s)+(4 if j>3 else 0)
def tank(i,j):
    if j==0: return 13 if 5<i<9 else 0
    if i in(0,15) and j in(1,2,7) or i in(1,14) and j==1: return 0
    if j==2 and 3<i<12: return 13
    return tone([0,1.25,1.7,1.25,1.,.8,.58,.4][j]*(.72 if i in(5,10) else 1))
def heap(i,j):
    if i>14 or j==0: return 0
    if j<3: return 0 if j<3-int(1.6+1.4*sin(i*.62)+.6) or not 0<i<14 else 6 if (i*5+j*3)%4 else 9
    return tone([0,0,0,1.4,1.02,.86,.74,.55][j]*(1.15 if i%4==0 else .9))
def psg(i,j):
    if j==0: return 0 if i<3 or i>11 else 6
    if j==5: return 12
    if j in(3,4) and 1<=i<=14 and (i-1)%4<2: return 10 if j==3 else 11
    return tone([1.12,.95,.96,.92,.84,.74,.6,.46][j]*(.72 if i in(0,15) else 1.05))
def eng(f,j):
    cab=11<=f<=17; top=0 if cab else 1 if f<11 else 3
    if j<top: return 0
    if f>=22 and j>=6: return 10 if (f+j)%2 else 9
    if j==5 or f>17 and j==4: return 12
    if cab and j in(2,3): return 10 if 13<=f<=15 else 1
    if f<11 and j in(2,3) and f%2==0: return 9
    return 9 if j==7 else tone([1.3,1.12,1.,.95,.9,.8,.68,.5][j]*(1.15 if j==top else .85))
def fast(f,j):
    top=0 if f<15 else [0,0,0,1,1,2,3,4,5][f-15]
    if j<top: return 0
    if j==5: return 12
    if j in(2,3) and 17<=f<=20: return 14 if j==2 else 15
    if j in(2,3) and f in(3,4,8,9,12,13): return 10 if j==2 else 11
    return tone([1.2,1.08,1.,.94,.88,.78,.66,.5][j]*(1.1 if f>19 and j==top else 1.03))
C=[]; rows=[]
for fn,n in((box,16),(two,16),(tank,16),(heap,16),(psg,16),(eng,24),(fast,24)):
    for i in range(n):
        c=sum(fn(i,j)<<j*4 for j in range(8)); 
        if c not in C: C.append(c)
        rows.append(C.index(c))
open(sys.argv[1],'w').write('/* made by train_gen.py */\nHI const u32 tr_col[%d]={%s};\n/* five cars of 16 columns: box, containers, tank, open, passenger; then two engines of 24, the nose last */\nHI const u8 tr_row[%d]={%s};\n'%(len(C),','.join('0x%x'%c for c in C),len(rows),','.join(map(str,rows)))); print(len(C),'columns',len(C)*4+len(rows),'bytes')
