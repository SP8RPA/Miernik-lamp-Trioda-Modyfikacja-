# Panel v9 • Bambu Studio AMS

Otwórz 3MF jako projekt. Panel skierowany przodem do góry. Filament 1 to panel, filament 2 to napisy. Użyj dwóch kolorów tego samego materiału. Sprawdź mapowanie AMS i podgląd po pocięciu, w tym wieżę czyszczącą. Nie rozdzielaj na osobne obiekty. Napisy zajmują Z 2,4–3 mm.
Szablon A4 drukuj 100%. Panel bez otworów narożnych.
Źródła wymagają OpenSCAD, DejaVu Sans, Montserrat Bold Italic, Python 3, Pillow, numpy, scipy i reportlab. Uruchom python3 make.py oraz python3 szablon.py.

## Maskownica v4

Od przodu antena po lewej i gniazdo USB-C po prawej. Obszar LCD ma środek przesunięty o 2,875 mm w stronę anteny względem środka mocowania. Otwór przy szkle 85,2 × 56,8 mm, wlot skosu 89,2 × 60,8 mm. Źródło wymiarów, strona 12 dokumentacji LCDWiki https://www.lcdwiki.com/res/E32R40T/E32R40T_E32N40T_Specification_V1.0.pdf

Zacznij od przymiarki na papierze. Cztery dystanse 4,6 mm między PCB i panelem zostawiają nominalnie 0,55 mm szczeliny nad ekranem. Dopasuj je do wysokości modułu, bez nacisku na dotyk i taśmę. Plik dystansów można odtworzyć poleceniem openscad -o Dystanse_CYD_4x_4p6mm.stl dystans.scad.
W v7 napis Miernik lamp PRO jest częścią białej wkładki AMS. Dysza 0,4 mm. Sprawdź kołnierze gniazd, zwłaszcza jeśli mają ponad 20 mm średnicy.
Wersja 6 dodaje znak SP8RPA w prawym dolnym rogu na tym samym filamencie co tytuł.
V7 • 7 otworów Ø12,2 mm. Luz nominalny 0,1 mm na stronę dla trzpienia Ø12 mm.
V8 • Obrys 192 × 132 × 3 mm. Dodano 1 mm na każdym boku i 0,5 mm na górze oraz dole.
V9 • 192 × 132 × 3 mm, narożniki R4, obwód od frontu R1 i z tyłu R0,4. Wszystkie napisy wyższe o 0,4 mm względem V8.
