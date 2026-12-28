// AVT5229 • SP8RPA • Front face +Z. Millimetres.
part=0; // 0 assembly, 1 base, 2 inlays
$fn=128;
module bore(x,y,d){ translate([x,y,-1]) cylinder(h=5,d=d); }
// R4 in plan, R1 on front, R0.4 against the bed
module blank(){
 hull() for(x=[4,188],y=[4,128]) translate([x,y,0])
   rotate_extrude($fn=64) polygon(concat([[0,0]],
    [for(a=[-90:15:0]) [3.6+0.4*cos(a),0.4+0.4*sin(a)]],
    [for(a=[0:10:90]) [3+cos(a),2+sin(a)]],[[0,3]]));
}
module grow(h){s=1+0.4/h;scale([s,s,1])children();}
heights=[5.062376,5.155184,5.254392,5.254392,5.062376,5.062376,5.155184];
module labels(h){
 translate([183,6,2.4]) grow(4.031418) linear_extrude(height=h)
  offset(r=0.055,$fn=12) text("SP8RPA",size=3.9,font="Montserrat:style=Bold Italic",spacing=1.10,halign="right",$fn=32);
 translate([82.4,122.05,2.4]) grow(7.220824) linear_extrude(height=h)
  text("Miernik lamp",size=5.3,font="Montserrat:style=Bold Italic",spacing=1.05,halign="center",$fn=32);
 translate([124.4,122.05,2.4]) grow(5.982712) linear_extrude(height=h)
  text("PRO",size=5.95,font="Montserrat:style=Bold Italic",spacing=1.06,halign="center",$fn=32);
 for(i=[0:6]) translate([23+i*24,96,2.4]) grow(heights[i])
 linear_extrude(height=h) text(["A1","A2","G2","G1","K","H1","H2"][i],size=5,font="DejaVu Sans:style=Bold",halign="center",valign="center");
}
translate([1,0.5,0]) {
if(part!=2) color("#232931") difference(){
 translate([-1,-0.5,0]) blank();
 // LCD center offset 2.875 mm toward antenna (left), USB right.
 translate([52.4,17.6,-1]) cube([85.2,56.8,5]);
 hull(){
  translate([52.4,17.6,1]) cube([85.2,56.8,0.01]);
  translate([49.4,14.6,4]) cube([91.2,62.8,0.01]);
 }
 for(x=[45.82,149.93],y=[19.36,72.64]) bore(x,y,3.4);
 for(i=[0:6]) bore(23+i*24,110,12.2);
 labels(1);
}
if(part!=1)color("white") labels(0.6);
}
