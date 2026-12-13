from pathlib import Path
import cairosvg,subprocess
from PIL import Image,ImageFont,ImageDraw
from xml.sax.saxutils import escape
out=Path('../../sfvita/assets')
def svg(name,w,h,body):
 raw=f'''<svg xmlns="http://www.w3.org/2000/svg" width="{w}" height="{h}" viewBox="0 0 {w} {h}">
 <defs>
 <linearGradient id="navy" x1="0%" y1="0%" x2="65%" y2="100%"><stop stop-color="#153546"/><stop offset="1" stop-color="#061320"/></linearGradient>
 <linearGradient id="sea" x1="0%" y1="0%" x2="85%" y2="85%"><stop stop-color="#b0ffed"/><stop offset="1" stop-color="#35e2be"/></linearGradient>
 <linearGradient id="fold" x1="0%" y1="0%" x2="10%" y2="100%"><stop stop-color="#56eac9"/><stop offset="1" stop-color="#118c88"/></linearGradient>
 </defs>{body}</svg>'''
 Path(name+'.svg').write_text(raw)
 cairosvg.svg2png(bytestring=raw.encode(),write_to=name+'.png',output_width=w*4,output_height=h*4)
def pack(name,file,w,h,fmt='PNG8'):
 subprocess.run(['convert',name+'.png','-resize',str(w)+'x'+str(h)+'!','-strip','-colors','248',fmt+':'+str(out/file)],check=True)
mark='''<path fill="url(#fold)" d="M17 29H41L70 95Q68 101 61 101H53Z"/>
<path fill="url(#sea)" d="M53 101L84 29H108L76 97Q74 101 68 101Z"/>
<path fill="#ff8166" d="M48 27Q48 23 52 25L74 36Q77 38 74 40L52 51Q48 53 48 49Z"/>'''
svg('icon',128,128,'<rect width="128" height="128" fill="url(#navy)"/>'+mark)
svg('mark',128,128,mark)
svg('gate',280,158,'''<rect width="280" height="158" fill="url(#navy)"/>
<rect x="4" y="4" width="272" height="150" rx="8" fill="none" stroke="#326075"/>
<g transform="translate(93 1) scale(.74)">'''+mark+'''</g>
<text x="140" y="124" text-anchor="middle" font-family="DejaVu Sans" font-size="38" letter-spacing="-2" font-weight="bold" fill="#f3f9ff">Vita<tspan fill="#50eaca">Flix</tspan></text>''')
pack('riviera','livearea/contents/bg.png',840,500)
pack('icon','icon0.png',128,128)
pack('mark','data/icon.png',192,192,'PNG32')
pack('gate','livearea/contents/gate.png',280,158)
for name in ['Regular','Bold']:
 font=ImageFont.truetype(str(out/'data'/('OpenSans-'+name+'.ttf')),34)
 im=Image.new('L',(768,672));d=ImageDraw.Draw(im);w=[]
 for i in range(224):
  c=chr(32+i) if i<95 or i>128 else 'ĄąĆćĘęŁłŃńŚśŹźŻżŒœ'.ljust(34)[i-95]
  d.text((i%16*48+3,i//16*48+36),c,font=font,fill=255,anchor='ls');w.append(round(font.getlength(c)))
 (out/'data'/(name+'.bin')).write_bytes(bytes(w)+im.tobytes())
