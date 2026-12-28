from reportlab.pdfgen.canvas import Canvas
from reportlab.lib.units import mm
from reportlab.pdfbase import pdfmetrics
from reportlab.pdfbase.ttfonts import TTFont
pdfmetrics.registerFont(TTFont('B','/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'))
c=Canvas('Szablon_AMS_v9.pdf',pagesize=(210*mm,297*mm));c.scale(mm,mm);c.translate(10,84)
def text(x,y,s,h=3.5):
 c.setFont('B',h);c.drawCentredString(x,y,s)
def hole(x,y,r):
 c.circle(x,y,r);c.line(x-r-1,y,x+r+1,y);c.line(x,y-r-1,x,y+r+1)
c.setLineWidth(.16)
text(95,192,'AVT5229   /   Panel AMS v9   •   192 × 132 × 3 mm',5.5)
text(95,179,'Widok od przodu   •   Druk A4 w skali 100% bez dopasowania')
text(95,166,'Odcinek kontrolny 100 mm')
c.line(45,161,145,161)
for x in [45,145]:c.line(x,159,x,163)
text(95,142,'GÓRA   /   Narożniki R4   •   krawędź przednia R1   •   tylna R0,4')
c.roundRect(-1,-0.5,192,132,4);c.rect(52.4,17.6,85.2,56.8);c.setDash(1,1);c.rect(50.4,15.6,89.2,60.8);c.setDash()
for x in [45.82,149.93]:
 for y in [19.36,72.64]:hole(x,y,1.7)
for i,s in enumerate('A1 A2 G2 G1 K H1 H2'.split()):
 x=23+i*24;hole(x,110,6.1)
text(95,48,'CYD 85,2 × 56,8 mm',5);text(95,39,'Środek 96 mm od lewej i 46,5 mm od dołu',3)
text(95,-13,'Mocowanie CYD 104,11 × 53,28 mm, Ø3,4 mm')
text(95,-24,'7 × Ø12,2 mm   •   21,5 mm od góry   •   pierwszy środek 24 mm od lewej   •   rozstaw 24 mm',3.3)
text(95,60,'← ANTENA                  USB-C →',3.3)
text(95,29,'Linia przerywana oznacza skos z przodu.',2.9)
text(95,-35,'Widok od przodu. Środek otworów CYD przesunięty o 2,875 mm w prawo.',3.1)
text(95,-45,'SP8RPA    /    AVT5229 PRO')
from check_title import top
for a,b,d in top("all"):
 a,b,d=[q-[1,.5] for q in (a,b,d)];p=c.beginPath();p.moveTo(*a);p.lineTo(*b);p.lineTo(*d);p.close();c.drawPath(p,stroke=0,fill=1)
c.save()
