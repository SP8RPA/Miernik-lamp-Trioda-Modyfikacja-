$fn=96;
for(x=[0,10],y=[0,10]) translate([x,y,0]) difference(){
 cylinder(h=4.6,d=6.4);
 translate([0,0,-1]) cylinder(h=7,d=3.4);
}
