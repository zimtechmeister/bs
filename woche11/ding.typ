#show math.equation.where(block: true): set align(left)
= 1
== a)
$
1 E i B = 2^60 B y t e\
S_v = 16 E i B\
S_v = 16 dot 2^60 B y t e\
S_v = 2^4 dot 2^60 B y t e\
S_v = 2^64 B y t e\
B_v = 64 B i t\
$

== b)
$
1 K i B = 2^10 B y t e\
S_p = 4 K i B\
S_p = 4 dot 2^10 B y t e\
S_p = 2^2 dot 2^10 B y t e\
S_p = 2^12 B y t e\
B_p = 12 B i t\
$

== c)
$
N_p = frac(S_v, S_p)\
N_p = frac(2^64 B y t e, 2^12 B y t e)\
N_p = 2^(64-12) P a g e s\
N_p = 2^52 P a g e s\
N_p = 4 P i P a g e s\
N_p = 4503599627370496 P a g e s\
$

== d)
$
N_p = 2^52 P a g e s\
S_(P T E) = 52 B i t\
$
weil speicher byteweise adressiert wird.\
$
(52 B i t) / 8 = 6.5 B y t e\
S_(P T E) = 7 B y t e
$

== e)
$52 B i t$ für Frame-Nummer\
$+ 1 B i t$ für Present-Bit\
$+ 1 B i t$ für Dirty-Bit\
$S_(P T E) = 54 B i t$\
weil speicher byteweise adressiert wird.\
$
(54 B i t) / 8 = 6.75 B y t e\
S_(P T E) = 7 B y t e
$

== f)
in dem beispiel verwende ich eine PTE größe von 8 Byte.
$
S_P = 4 K i B\
S_P = 2^12 B y t e\
S_(P T E) = 8 B y t e\
B I_P = S_P / S_(P T E)\
B I_P = log_2((2^12 B y t e) / (8 B y t e))\
B I_P = 9 B i t\
$

== g)
$
B_V = 64 B i t\
S_P = 4 K i B\
S_P = 2^12 B y t e\
B I_(P O F F) = 12 B i t\

B_(O P) = B_V - B I_P - B I_(P O F F)\
B_(O P) = 64 B i t - 9 B i t - 12 B i t\
B_(O P) = 43 B i t\
$

= 2
== a)
Damit Software eine andere Software überwachen kann, müsste sie bei jedem
einzelnen Befehl eingreifen. Wenn das Betriebssystem eine reine
Software-Instanz wäre, die im selben Speicherraum wie die Anwendungen läuft,
könnte eine bösartige oder fehlerhafte Anwendung einfach den Code des
Betriebssystems überschreiben oder umgehen.
Ohne eine Trennung auf Hardware-Ebene (die sogenannten Privileg-Ebenen oder
Ringe) gäbe es keine Instanz, die vertrauenswürdig genug wäre, um das System zu
kontrollieren und zu schützen.

== b)
In modernen Systemen wird dieser Schutz durch das Zusammenspiel von Hardware
(CPU/MMU) und Software (Kernel) realisiert.
1. Privileg-Ebenen (Ringe): Die Hardware unterscheidet zwischen einem
   privilegierten Modus (Kernel-Mode, Ring 0) und einem eingeschränkten Modus
   (User-Mode, Ring 3). Nur der Kernel darf die Speichertabellen konfigurieren.
2. Virtuelle Speicherverwaltung: Anwendungen arbeiten nie direkt mit physischen
   Adressen, sondern mit virtuellen. Die Hardware-Einheit MMU (Memory
   Management Unit) übersetzt diese mithilfe von Seitentabellen (Page Tables)
   in physische Adressen.
3. Zugriffsrechte (Permissions): In diesen Tabellen definiert das
   Betriebssystem für jeden Speicherbereich Bits für Lesen (R), Schreiben (W)
   und Ausführen (X).

== c)
- Ring 0: Betriebssystemkern (höchste Privilegien).
  - Zugriff auf komplette Hardware (RAM, Festplatte, Uhren/Counter,
    I/O-Schnittstellen).
- Ring 3: Anwendungsebene (niedrigste Privilegien).
  - Anwendungsprogramme laufen hier typischerweise.
  - Nutzung privilegierter Operationen nur via System Call
