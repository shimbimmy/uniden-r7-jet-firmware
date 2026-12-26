# shots.py OUT.raw ELF : the three pictures at the top of the page, drawn by the installer's own edition (out/ui_installer.bin)
import sys,os; os.environ['LIGHT']='1'; H=os.path.dirname(os.path.abspath(__file__)); out,elf=map(os.path.abspath,sys.argv[1:3]); sys.path.insert(0,H+'/../tools'); from fast import *
S=syms(elf); f=open(out,'wb')
for ev,ex,bg,ph,u,hour,snow in((32,0,2,300,200,21,0),(3,0,0,2400,150,13,1),(16,0,3,300,150,20,0)):
    z=R7(H+'/out/ui_installer.bin'); z.w8(0x200008ec+0xd1,1); z.w8(0x200008ec+0xc0,1); z.w8(0x20001f01,22); z.w8(0x20001f02,128|bg<<4); z.w8(0x200005be,1,hour,30,1,62,0,78,3,0); z.w8(0x20000570,0,27,1 if snow else 9,10,18,0)
    for i in range(46): t=(720 if snow else 3600)+u-46+i; z.w16(0x20001f04,t); z.w16(0x20001fca,ph); z.w8(0x20001f03,ex); z.w8(0x20001fc4,64|ev); z.w8(0x20001f0c,0); z.w8(0x20001fdc,0,0); z.call(S['my_scan'],0)
    f.write(z.fbuf())
