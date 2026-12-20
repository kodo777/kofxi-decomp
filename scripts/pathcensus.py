#!/usr/bin/env python3
"""PATH1/PATH2/VU census for the port (docs/PORT.md, M1 step 0): which functions reach the VIF0/VIF1/DMA/GIF/VU/GS-privileged
register spaces (lui + 16-bit offset, within 40 instructions), and which use COP2 (VU0 macro mode, VCALLMS micro mode, LQC2/SQC2).
Functions in the game ranges are marked *. usage: python3 -I scripts/pathcensus.py"""
import os, struct, sys, collections
R = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(R)
sys.path.insert(0, os.path.join(R, 'scripts/mipsdiff')); sys.argv = sys.argv[:1]; import mipsdiff as M
E=open('orig/SLPS_256.60','rb').read(); BASE=0xFFF00
W=lambda a: struct.unpack_from('<I',E,a-BASE)[0]; sx=lambda v: v-0x10000 if v&0x8000 else v
GAME=((0x12E830,0x1A8250),(0x2FDFF0,0x358400))
isg=lambda pc: any(l<=pc<h for l,h in GAME)
def region(a):
    if 0x10008000<=a<0x10009000: return 'D0 VIF0 DMA'
    if 0x10009000<=a<0x1000A000: return 'D1 VIF1 DMA'
    if 0x1000A000<=a<0x1000B000: return 'D2 GIF DMA'
    if 0x1000B000<=a<0x1000E000: return 'D3-9 DMA'
    if 0x1000E000<=a<0x1000F000: return 'DMAC ctrl'
    if 0x10003800<=a<0x10003C00: return 'VIF0 regs'
    if 0x10003C00<=a<0x10004000: return 'VIF1 regs'
    if 0x10003000<=a<0x10003800: return 'GIF regs'
    if 0x10004000<=a<0x10005000: return 'VIF0 FIFO'
    if 0x10005000<=a<0x10006000: return 'VIF1 FIFO'
    if 0x10006000<=a<0x10007000: return 'GIF FIFO'
    if 0x11000000<=a<0x11004000: return 'VU0 micro/data'
    if 0x11004000<=a<0x11008000: return 'VU0 mem'
    if 0x11008000<=a<0x1100C000: return 'VU1 micro mem'
    if 0x1100C000<=a<0x11010000: return 'VU1 data mem'
    if 0x12000000<=a<0x12002000: return 'GS priv'
    if 0x1000F000<=a<0x10010000: return 'INTC/SIF/misc'
    return None
hits=collections.defaultdict(set)
hi={};age={}
cop2=collections.defaultdict(set)
for pc in range(0x100000,0x358400,4):
    w=W(pc); op=w>>26; rs=(w>>21)&31; rt=(w>>16)&31
    for r in list(age):
        age[r]+=1
        if age[r]>40: del age[r]; hi.pop(r,None)
    if op==18:   # COP2
        fmt=rs
        kind='qmfc2/qmtc2/cfc2/ctc2' if fmt in (1,2,5,6) else 'bc2' if fmt==8 else ('vcallms' if (w&0x3F)==0x38 else 'vcallmsr' if (w&0x3F)==0x39 else 'VU0 macro op')
        cop2[kind].add(M.func_start(pc))
    if op in (54,62): cop2['lqc2/sqc2'].add(M.func_start(pc))
    if op==15: hi[rt]=(w&0xFFFF)<<16; age[rt]=0; continue
    if rs in hi and (op in (9,25,13) or 32<=op<=63):
        a=(hi[rs]|(w&0xFFFF)) if op==13 else (hi[rs]+sx(w&0xFFFF))&0xFFFFFFFF
        r=region(a)
        if r: hits[r].add((M.func_start(pc),'game' if isg(pc) else 'lib'))
names={v:k for k,v in M.symbols().items()}
for r,s in sorted(hits.items()):
    fs=sorted(s); g=[f for f,k in fs if k=='game']
    print('%-16s %3d functions (game %d): %s'%(r,len(fs),len(g),' '.join('%s%s'%(names.get(f,'%x'%f),'*' if k=='game' else '') for f,k in fs[:14])))
for k,s in cop2.items():
    g=[f for f in s if isg(f)]
    print('COP2 %-22s %3d functions (game %d): %s'%(k,len(s),len(g),' '.join(names.get(f,'%x'%f) for f in sorted(s)[:12])))
