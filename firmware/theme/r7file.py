# r7file.py : reads and writes the R7's update file. written for this project from the layout of the file; it holds no code of Uniden's and none of a firmware toolkit (the same work as installer/core.js)
#   python3 r7file.py     checks the file in ../stock and takes out what the build and the tests need (../ref/, stays on your computer)
import glob,hashlib,os,sys
import numpy as np
H=os.path.dirname(os.path.abspath(__file__)); UI,UILEN,GPS,GPSLEN,DB=24,195072,0x4ba2a,40960,2447930
FRONT='bc1f42b896a580497d7ef1bef637d5599b0679234cf2bb7c69cee68f2845d647'          # sha256 of everything before the camera list in Uniden's R7 file 1.53. the list itself changes every few weeks
def decode(key,d):          # each group of four bytes is stored as two-bit slices, with a number added to every byte
    a=np.frombuffer(bytes(d),np.uint8).reshape(-1,4); return (np.stack([sum((a[:,j]>>2*k&3)<<2*j for j in range(4)) for k in range(4)],1).astype(np.uint8)-np.uint8(key)).tobytes()
def encode(key,p):
    a=np.frombuffer(bytes(p),np.uint8).reshape(-1,4)+np.uint8(key); return np.stack([sum((a[:,k]>>2*j&3)<<2*k for k in range(4)) for j in range(4)],1).astype(np.uint8).tobytes()
def stock():          # Uniden's own file: the only .bin in stock/
    f=glob.glob(H+'/../stock/*.bin')
    if len(f)!=1: sys.exit('Put Uniden\'s R7 firmware 1.53 (one .bin file) in the folder "stock".')
    b=open(f[0],'rb').read()
    if hashlib.sha256(b[:DB]).hexdigest()!=FRONT: sys.exit('The file in "stock" is not Uniden\'s own R7 firmware 1.53. Download it from Uniden again.')
    return b
if __name__=='__main__':
    b=stock(); os.makedirs(H+'/../ref',exist_ok=True); open(H+'/../ref/ui.bin','wb').write(decode(182,b[UI:UI+UILEN])); open(H+'/../ref/gps.bin','wb').write(decode(183,b[GPS:GPS+GPSLEN])); print('Uniden file 1.53: ok')
