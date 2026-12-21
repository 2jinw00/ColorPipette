from PIL import Image,ImageDraw,ImageFont
from pathlib import Path
R=Path(__file__).parent
FONT='/usr/share/fonts/opentype/noto/NotoSansCJK-Regular.ttc'
BOLD='/usr/share/fonts/opentype/noto/NotoSansCJK-Bold.ttc'
def font(size,bold=False):return ImageFont.truetype(BOLD if bold else FONT,size,index=1)
def txt(d,xy,text,size=24,color='#253C35',bold=False):d.text(xy,text,font=font(size,bold),fill=color)
def paste_render(canvas,name,rect):
 im=Image.open(R/name).convert('RGBA');b=im.getchannel('A').getbbox();im=im.crop(b)
 x,y,w,h=rect;im.thumbnail((w,h),Image.Resampling.LANCZOS)
 canvas.paste(im,(x+(w-im.width)//2,y+(h-im.height)//2),im)
W,H=1680,1200
im=Image.new('RGB',(W,H),'#F3F5F0');d=ImageDraw.Draw(im)
txt(d,(70,44),'COLOR PIPETTE',20,'#39745B',True)
txt(d,(70,80),'손에 쥐는 컬러피펫 · P1',48,bold=True)
txt(d,(72,150),'마이크로피펫형 외장 / 표면 접촉 / 엄지로 누르며 듣기',24,'#61716A')
d.rounded_rectangle((60,218,875,1095),30,fill='#E6EBE3')
paste_render(im,'assembled_render.png',(100,252,420,795))
paste_render(im,'rear_render.png',(490,335,330,670))
txt(d,(202,1047),'앞면',22,'#61716A');txt(d,(620,1047),'뒤쪽',22,'#61716A')
items=[('01','엄지 누름판','누르는 동안 색 수집·소리 재생'),
 ('02','7색 슬라이더','7구간 위치 선택 + 기준색 다시 듣기'),
 ('03','접촉형 센서 팁','TCS34725 + 검정 연질 접촉 링'),
 ('04','USB-C 충전','내부 배터리·스피커를 위한 배치'),
 ('05','분할 조립 구조','앞뒤 케이스 + 볼트 8개')]
for i,(n,title,desc) in enumerate(items):
 y=247+i*136
 d.rounded_rectangle((935,y,994,y+45),10,fill='#DCE8DE')
 txt(d,(948,y+5),n,22,'#32654D',True)
 txt(d,(1016,y-1),title,29,bold=True)
 txt(d,(1016,y+50),desc,22,'#61716A')
d.rounded_rectangle((935,955,1618,1095),20,fill='#E1E9E0')
txt(d,(970,975),'208 mm',40,bold=True)
txt(d,(1225,990),'손잡이 38 × 34 mm',25)
txt(d,(970,1040),'색 표시는 도색·스티커 적용 표현',20,'#61716A')
txt(d,(72,1135),'실제 CAD 렌더 · 실물 출력/조립 전 시제품 · 전자부품·펌웨어는 별도 제작',21,'#61716A')
im.save(R/'preview.png')

im=Image.new('RGB',(W,H),'#F3F5F0');d=ImageDraw.Draw(im)
txt(d,(70,45),'P1 / ASSEMBLY LAYOUT',20,'#39745B',True)
txt(d,(70,82),'앞뒤로 열고, 부품을 나누어 배치',43,bold=True)
txt(d,(72,150),'전자부품은 실제 제품 CAD가 아닌 외형 치수 블록입니다.',23,'#61716A')
d.rounded_rectangle((60,215,910,1095),30,fill='#E6EBE3')
paste_render(im,'exploded_render.png',(80,230,810,835))
sections=[('위쪽','누름축 · 택트 스위치\nESP32-S3 Feather · 슬라이더'),
('중앙','LiPo 배터리 · I2S 앰프\n스피커 · 기준색 재생 버튼'),
('아래쪽','TCS34725 센서 · 고정 프레임\n검정 TPU 접촉 링')]
for i,(title,desc) in enumerate(sections):
 y=260+i*220
 txt(d,(975,y),title,31,bold=True)
 for j,line in enumerate(desc.split('\n')):txt(d,(975,y+59+j*40),line,25,'#61716A')
d.rounded_rectangle((955,957,1618,1088),18,fill='#E1E9E0')
txt(d,(985,975),'포함 파일',24,bold=True)
txt(d,(985,1018),'STL · STEP · CAD 소스 · 한국어 조립 안내',23)
txt(d,(72,1135),'P1: 치수 기반 조립 검토 모델. 커넥터·배선·출력 공차는 실물 가조립으로 확인합니다.',21,'#61716A')
im.save(R/'layout.png')
