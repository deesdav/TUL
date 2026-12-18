# ALD: tahák ke zkoušce

Klikni na otázku a pod ní se rozbalí odpověď. Otevřených jich může být víc najednou.

## 1 Datové typy a jejich rozdělení

Datový typ určuje **jaké hodnoty** může proměnná mít, **jaké operace** s nimi jdou dělat a **jak se uloží v paměti**. Dělí se na jednoduché, strukturované, ukazatele a abstraktní (ADT).

- **Jednoduché**
  - **ordinální**: každá hodnota má předchůdce a následníka (int, char, bool, enum, interval). Dají se použít jako index pole.
  - **neordinální**: float, double. Následník neexistuje, mezi dvěma reálnými čísly je nekonečně dalších.
- **Strukturované**: pole, řetězec, záznam (struct), union, množina, n-tice.
- **Ukazatel**: adresa v paměti, základ dynamických struktur.
- **Abstraktní (ADT)**: zásobník, fronta, seznam, strom, mapa…

Bonus k zapamatování: reálná čísla se nesmí porovnávat přes ==, protože 0,1 + 0,2 ≠ 0,3. Porovnávají se s tolerancí.

## 2 Strukturované DT, co víte o polích a řetězcích

Strukturovaný typ skládá víc hodnot do jedné proměnné. **Pole** má pevný počet prvků **stejného typu** uložených **za sebou**, přístup indexem je O(1). **Řetězec** je posloupnost znaků.

### Pole

- Adresu prvku spočítám: `adr(a[i]) = adr(a) + i · velikost prvku`. Proto je přístup O(1).
- Index od 0. Vícerozměrné pole se ukládá po řádcích.

### Řetězec

- Ukončený nulou `'\0'` (C): délka se musí spočítat, O(n).
- Délka uložená na začátku (Pascal): délka hned, O(1).
- Neměnný objekt (Java, Python): každá „změna“ vytvoří nový řetězec.

### Další strukturované typy

- **Záznam (struct)**: položky různých typů, přístup jménem.
- **Union**: položky sdílí stejnou paměť.

## 3 ADT - co to je, které znáte, výhody, zákl. operace nad ADT kontejnery

ADT (abstraktní datový typ) je **popis dat a operací nad nimi, nezávislý na implementaci**. Uživatel vidí jen rozhraní (např. push, pop), jak je to uvnitř uděláno, je skryté.

- **Které znám**: zásobník, fronta, deque, kruhový buffer, seznam, dynamické pole, množina, mapa, strom, halda, graf.
- **Výhody**: implementace jde vyměnit bez změny programu, data nejde zvenku poškodit (zapouzdření), dají se znovu použít (knihovny).
- **Operace nad kontejnerem**: vytvoření (init), počet prvků a test prázdnosti (size, isEmpty), vložení (insert, push), odebrání (remove, pop), přístup k prvku (get, top), vyprázdnění (clear). Navíc často průchod a vyhledání.

## 4 Kritéria pro rozčlenění ADT, typ ukazatel

ADT se dělí podle 3 kritérií: **počet prvků** (statické / dynamické), **typ prvků** (homogenní / heterogenní) a **následník** (lineární / nelineární). **Ukazatel** je proměnná, ve které je uložená **adresa** jiného místa v paměti.

- **Statická**: počet prvků se nemění (pole). **Dynamická**: mění se za běhu (seznam).
- **Homogenní**: všechny prvky stejného typu. **Heterogenní**: různé typy (záznam).
- **Lineární**: každý prvek má max. 1 následníka (seznam, fronta). **Nelineární**: víc následníků (strom, graf).

### Ukazatel

- `&x` = adresa proměnné, `*p` = hodnota na adrese, `NULL` = ukazuje nikam.
- Díky ukazatelům jde alokovat paměť za běhu (malloc / free) a stavět dynamické struktury (seznamy, stromy).
- Typické chyby: zapomenuté uvolnění paměti (memory leak), ukazatel na už uvolněnou paměť, přístup přes NULL.

## 5 Popište LIFO, FIFO - vše o co nich víte

**LIFO** (Last In, First Out) = **zásobník**: co přišlo poslední, odchází první, vše se děje jen na vrcholu. **FIFO** (First In, First Out) = **fronta**: vkládá se na konec, bere se ze začátku. Všechny operace jsou O(1).

### Zásobník (LIFO)

- Operace: **push** (vlož na vrchol), **pop** (vyndej z vrcholu), **top** (podívej se na vrchol).
- Implementace: pole + index vrcholu, nebo spojový seznam.
- Chyby: přetečení (plný), podtečení (pop z prázdného).
- Použití: kontrola závorek, volání funkcí a rekurze, tlačítko Zpět (undo).

A B C ↑

vrchol je vpravo, pop() vrátí C

### Fronta (FIFO)

- Operace: **enqueue** (vlož na konec), **dequeue** (vyndej ze začátku), **front** (podívej se na první).
- Implementace: spojový seznam s ukazateli na začátek i konec, nebo kruhový buffer.
- Použití: tisková fronta, plánování procesů, vyrovnávací paměti.

A B C D

A odchází první, D přišlo poslední

## 6 Popište Kruhový buffer - princip, vlastnosti,možnost použití atd.

Kruhový buffer je **fronta v poli pevné délky N**. Má index **head** (odkud čtu) a **tail** (kam zapisuju). Na konci pole se index vrátí na 0: `i = (i + 1) % N`. Nic se neposouvá, takže čtení i zápis jsou O(1).

- **Plný a prázdný** buffer mají oba `head == tail`. Proto se vede počítadlo **count** (prázdný: 0, plný: N).
- **Vlastnosti**: pevná paměť, O(1), žádné posouvání prvků. Když je plný, nový zápis se odmítne, nebo přepíše nejstarší data.
- **Použití**: vyrovnávací paměť (zvuk, síť, klávesnice), posledních N záznamů logu.

Vyzkoušej si to (N = 8, H = head, T = tail):

0

1

2

**D** 3 *H*

**E** 4

**F** 5

6 *T*

7

Head = 3, tail = 6, count = 3. Zapiš ještě 3× a uvidíš, jak tail přeskočí z 7 na 0.

## 7 Popište ADT Seznam, rozdíl oproti LIFO (resp. FIFO)

Seznam je posloupnost prvků, do které můžu vkládat a odebírat **kdekoli**, a to na místě **ukazovátka (kurzoru)**. Zásobník a fronta pracují **jen na koncích**. Seznam se obvykle dělá jako **spojový seznam**: každý uzel nese data a ukazatel na další uzel.

- **Druhy**: jednosměrný, obousměrný (zná i předchůdce), kruhový (poslední ukazuje na první).
- **Vložení za uzel P**: nový uzel napřed ukáže na P->dalsi, pak P ukáže na nový uzel. Opačné pořadí by ztratilo zbytek seznamu.
- **Výhoda** oproti poli: vložení a smazání je O(1), když už mám ukazatel na dané místo.
- **Nevýhoda**: k i-tému prvku se musím dojít, O(n).

## 8 Popište ADT Heap - princip, vlastnosti,možnost použití

Halda je **úplný binární strom** (plní se po patrech zleva), kde **rodič ≥ oba potomci** (max-halda). V kořeni je proto vždy **maximum**. Ukládá se do obyčejného **pole**.

max-halda, v poli \[9, 8, 7, 5, 2, 3\]

- V poli: levý potomek `2i+1`, pravý `2i+2`, rodič `(i−1)/2`.
- Přečtení maxima O(1). Vložení a odebrání maxima O(log n), prvek se „prosévá“ nahoru nebo dolů.
- Postavení haldy z pole: O(n).
- **Použití**: prioritní fronta, HeapSort, hledání k největších prvků.

## 9 Popište ADT Dynamické pole, srovnání, princip, výhody atd.

Dynamické pole je pole, které **umí růst**. Má rezervu (**kapacitu**), a když se zaplní, vytvoří se pole **2× větší** a prvky se do něj zkopírují. Přidání na konec je proto **amortizovaně O(1)**.

7 3 9 4 5

kapacita 4 byla plná, tak se zdvojnásobila na 8

- **Amortizovaně O(1)**: kopírování O(n) je drahé, ale vzácné. Rozpočítané na všechna vložení vyjde O(1) na prvek.
- **× statické pole**: to má pevnou velikost.
- **× spojový seznam**: dynamické pole má přístup indexem O(1), ale vkládání doprostřed je O(n).
- Příklady: Java ArrayList, Python list, C++ vector.

## 10 ADT Množina - co o něm víte

Množina obsahuje **každý prvek nejvýš jednou** a **nezáleží v ní na pořadí**. Hlavní operace je **test, jestli prvek obsahuje**. Dále sjednocení, průnik a rozdíl.

- Operace: add, remove, contains, sjednocení (A ∪ B), průnik (A ∩ B), rozdíl (A ∖ B).
- **Implementace**: hašovací tabulkou (contains O(1)), vyhledávacím stromem (O(log n), prvky drží seřazené), nebo bitovým vektorem pro malý rozsah hodnot (bit i = 1, když i patří do množiny).

## 11 Definice algoritmu, jeho vlastnosti

Algoritmus je **přesně určený postup řešení problému**, který vede od vstupních dat k výsledku konečným počtem jednoznačných kroků. Vlastnosti: **hromadnost, determinovanost, konečnost, rezultativnost**.

- **Hromadnost**: řeší celou třídu úloh, ne jednu konkrétní (průměr z libovolných n čísel).
- **Determinovanost**: každý krok jednoznačně určuje další, stejný vstup dá stejný výsledek.
- **Konečnost**: skončí po konečném počtu kroků v rozumném čase.
- **Rezultativnost**: pro správná data dá vždy správný výsledek.

Dělení: iterativní × rekurzivní, deterministické × nedeterministické, sériové × paralelní × distribuované.

## 12 Co víte o složitosti algoritmu ? Jaké typy znáte ?

Složitost říká, jak roste **počet operací** (časová) nebo **potřebná paměť** (prostorová), když roste velikost vstupu N. Zapisuje se **O-notací** a konstanty se zanedbávají, třeba 3N + 5 je O(N).

- **Časová**: počet operací, zjednodušeně počet porovnání.
- **Prostorová**: kolik paměti algoritmus potřebuje navíc.
- **Nejlepší / průměrný / nejhorší případ**.
- **Amortizovaná**: průměr na jednu operaci v delší řadě operací (dynamické pole: přidání je O(1), i když občas kopíruje).
- **Třídy od nejlepší**: O(1) \< O(log N) \< O(N) \< O(N log N) \< O(N²) \< O(2ᴺ) \< O(N!).
- Rychlejší počítač špatnou složitost nezachrání: u O(2ᴺ) zvládne 1000× rychlejší stroj jen asi o 10 prvků víc.

## 13 Co víte o rekurzi a backtracingu?

**Rekurze** znamená, že funkce volá sama sebe na **menší verzi problému**, dokud nedojde k ukončovací podmínce. **Backtracking** staví řešení krok po kroku. Když narazí na slepou uličku, **vrátí se o krok zpět** a zkusí jinou možnost.

### Rekurze

- 3 pravidla: musí mít **ukončovací podmínku**, každé volání musí problém **zmenšit** a podmínka konce se testuje **jako první**.
- Příklad: n! = n · (n−1)!, 0! = 1.
- Každé volání zabírá místo na zásobníku. Moc hluboká rekurze skončí přetečením zásobníku.
- Naivní rekurzivní Fibonacci počítá to samé pořád dokola (exponenciálně). **Memoizace** (ukládání výsledků) to zrychlí na O(n).
- Každou rekurzi lze přepsat na cyklus.

### Backtracking

- Příklad **8 dam**: dámy pokládám po řádcích. Když v řádku nejde nic položit, odeberu poslední dámu a zkusím ji dát jinam. Řešení je 92.
- Větve, které nikam nevedou, se rovnou zahazují (ořezávání).
- Použití: sudoku, bludiště, permutace.

## 14 Sorting - co to je, jejich dělení podle typu dat, BogoSort, zajíci a želvy

Řazení (sorting) přeuspořádá prvky tak, aby šly **od nejmenšího po největší**. Podle dat se sorty dělí na **vnitřní** (data jsou v RAM) a **vnější** (data jsou na disku), a na **porovnávací** (porovnávají a \< b, nejlépe O(n log n)) a **nekomparativní** (využijí, že jsou to čísla z malého rozsahu, až O(n)).

### Co znamenají vlastnosti u každého sortu

**Čas**: kolik operací sort potřebuje (např. O(n²)). Když se liší, uvádím nejlepší / průměrný / nejhorší případ.

**Paměť**: kolik paměti potřebuje **navíc** kromě samotného pole. O(1) znamená, že řadí přímo v poli („na místě“).

**Stabilní**: prvky se **stejnou hodnotou** zůstanou ve stejném pořadí jako na vstupu. Hodí se, když řadím podle víc věcí (nejdřív podle jména, pak podle ročníku a jména zůstanou seřazená).

**Přirozený**: na **skoro seřazených** datech je rychlejší než na náhodných.

### BogoSort

Náhodně **zamíchá**, zkontroluje, jestli je seřazeno, a **opakuje**. Průměrně O(n · n!), může běžet donekonečna. Je to ukázka, jak to nedělat.

**BogoSort** krok 1 / 3

1

2

4

3

Výchozí pole. Postup: zamíchej → zkontroluj → opakuj.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### Zajíci a želvy

Problém BubbleSortu. **Zajíc** je velký prvek na začátku: doběhne na konec za jeden průchod. **Želva** je malý prvek na konci: posune se jen **o 1 místo za průchod**, takže jedna želva způsobí skoro n průchodů. Řeší to **ShakerSort** a **CombSort**.

**BubbleSort a želva** krok 1 / 44

2

3

5

7

8

9

11

1

Výchozí pole. Porovnávám sousední dvojice zleva doprava.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

Želva 1 na konci: každý průchod ji posune jen o jedno místo.

## 15 Popište princip ShakerSortu a HeapSortu

**ShakerSort** je BubbleSort, který **chodí střídavě tam a zpátky**: tam vynese největší prvek na konec, zpátky vynese nejmenší na začátek. Tím řeší želvy. **HeapSort** postaví z pole **max-haldu**, pak opakovaně dá maximum z kořene na konec pole a haldu opraví.

### ShakerSort

- Průchod doprava prohazuje sousedy a maximum skončí na konci.
- Průchod doleva přenese minimum na začátek.
- Seřazená část roste z obou stran. Když průchod nic neprohodí, končí.

Čas: **O(n²)**, nejlépe O(n) Paměť: **O(1)** Stabilní: **ano** Přirozený: **ano**

**ShakerSort** krok 1 / 57

3

21

23

20

25

10

22

30

5

30

Výchozí pole. Střídám průchod doprava a doleva.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### HeapSort

1. Postav z pole max-haldu (největší prvek je v kořeni).
2. Prohoď kořen s posledním prvkem haldy, maximum je tím na správném místě.
3. Zmenši haldu o 1 a nový kořen nech „propadnout“ dolů na správné místo.
4. Opakuj, dokud halda nemá jen 1 prvek.

Čas: **O(n log n)** vždy Paměť: **O(1)** Stabilní: **ne** Přirozený: **ne**

**HeapSort** krok 1 / 40

4

8

25

7

15

19

24

12

1\. fáze: stavím max-haldu (rodič ≥ potomci). Potomci uzlu i jsou na 2i+1 a 2i+2.

Halda jako strom: rodič ≥ potomci. Šedé číslo u uzlu = index v poli, průhledně zelené uzly už z haldy vypadly na konec pole.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

Nahoře je pole (sloupce), pod ním totéž pole nakreslené jako strom. Levý potomek uzlu i je na indexu 2i+1, pravý na 2i+2.

## 16 Popište princip SelectSortu a BubbleSortu

**SelectSort** najde v neseřazené části **minimum** a dá ho na její začátek. **BubbleSort** porovnává **sousední dvojice** a prohazuje je, takže největší prvek „probublá“ na konec. Oba jsou O(n²).

### SelectSort

- Vlevo roste seřazená část. V pravé části najdu minimum a prohodím ho s jejím prvním prvkem.
- Udělá málo výměn (max. n − 1), ale porovnává vždycky všechno.

Čas: **O(n²)** vždy Paměť: **O(1)** Stabilní: **ne** Přirozený: **ne**

**SelectSort** krok 1 / 79

25

11

30

4

16

4

15

21

19

17

Výchozí pole. Vlevo poroste seřazená část.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### BubbleSort

- Jdu zleva a sousedy ve špatném pořadí prohodím. Po každém průchodu je další největší prvek na konci.
- Když průchod neudělá žádnou výměnu, je hotovo.
- Má problém se želvami (otázka 14).

Čas: **O(n²)**, nejlépe O(n) Paměť: **O(1)** Stabilní: **ano** Přirozený: **ano**

**BubbleSort** krok 1 / 70

11

5

7

20

25

18

15

25

7

9

Výchozí pole. Porovnávám sousední dvojice zleva doprava.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 17 Popište princip InsertSortu a QuickSortu

**InsertSort** funguje jako řazení karet v ruce: vezme další prvek a **zasune ho na správné místo** mezi už seřazené. **QuickSort** zvolí **pivot** a rozdělí pole na prvky **menší** (vlevo) a **větší** (vpravo). Pivot je pak na svém místě a obě části se seřadí stejně (rekurzivně).

### InsertSort

- Prvek posouvám doleva, dokud je vlevo od něj větší prvek.
- Na skoro seřazených datech je skoro O(n). Nejlepší pro malá pole, proto ho používá i TimSort a IntroSort.

Čas: **O(n²)**, nejlépe O(n) Paměť: **O(1)** Stabilní: **ano** Přirozený: **ano**

**InsertSort** krok 1 / 52

4

3

7

20

6

4

18

29

25

9

Výchozí pole. První prvek tvoří seřazenou část.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### QuickSort

- Princip rozděl a panuj. Hlavní práce je v rozdělení podle pivota.
- **Volba pivota**: první nebo poslední prvek (na seřazených datech dává nejhorší případ), náhodný prvek, medián ze tří.
- Nejhorší případ O(n²) nastane, když je pivot pořád nejmenší nebo největší prvek.
- V praxi bývá nejrychlejší.

Čas: **O(n log n)**, nejhůř O(n²) Paměť: **O(log n)** Stabilní: **ne** Přirozený: **ne**

**QuickSort** krok 1 / 51

2

28

7

7

25

10

22

18

17

11

Výchozí pole. Pivot = poslední prvek úseku (Lomuto).

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 18 Popište princip MergeSortu a CombSortu

**MergeSort** rozdělí pole **na poloviny**, každou seřadí (rekurzivně) a pak dvě seřazené poloviny **slije**: porovnává jejich začátky a menší dá do výsledku. **CombSort** je vylepšený BubbleSort: porovnává prvky vzdálené o **mezeru** a mezeru postupně zmenšuje (dělí 1,3) až na 1.

### MergeSort

- Dělí, dokud nezbydou jednotlivé prvky (ty jsou seřazené samy o sobě).
- Pole se rozpůlí log n krát a na každé úrovni se slévá n prvků, celkem n log n, a to vždy.
- Potřebuje pomocné pole.

Čas: **O(n log n)** vždy Paměť: **O(n)** Stabilní: **ano** Přirozený: **ne**

**MergeSort** krok 1 / 73

10

10

18

26

7

30

30

21

23

6

Výchozí pole. Dělím na poloviny až na jednotlivé prvky, pak slévám.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### CombSort

- Velké skoky rychle přesunou želvy dopředu.
- Když mezera klesne na 1, je z toho obyčejný BubbleSort a ten doběhne do konce.

Čas: **≈ n log n**, nejhůř O(n²) Paměť: **O(1)** Stabilní: **ne** Přirozený: **ne**

**CombSort** krok 1 / 57

2

16

11

4

20

8

24

27

16

16

Výchozí pole. Mezera začíná na n = 10 a pokaždé se vydělí 1,3.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 19 Popište princip ShellSortu a CountingSortu

**ShellSort** je vylepšený InsertSort: nejdřív řadí prvky vzdálené o **krok h** a krok postupně zmenšuje až na 1. Na konci jsou data skoro seřazená a poslední InsertSort je rychlý. **CountingSort** nic neporovnává: **spočítá, kolikrát** je tam každá hodnota, a podle počtů vypíše výsledek.

### ShellSort

- Posloupnost kroků např. Knuthova: …, 13, 4, 1.
- Malé prvky se díky velkým krokům rychle dostanou dopředu.

Čas: **≈ O(n1,5)** Paměť: **O(1)** Stabilní: **ne** Přirozený: **částečně**

**ShellSort** krok 1 / 44

26

27

11

14

22

16

5

23

14

28

Knuthovy kroky …, 13, 4, 1. Začínám h = 4.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### CountingSort

- Jen pro celá čísla z **malého rozsahu k** (např. 0–6).
- 1\) Spočítej výskyty každé hodnoty. 2) Každou hodnotu vypiš tolikrát, kolikrát se vyskytla.
- Nevhodný, když je rozsah hodnot obrovský.

Čas: **O(n + k)** Paměť: **O(n + k)** Stabilní: **ano** Přirozený: **–**

**CountingSort** krok 1 / 20

3

1

0

2

0

2

2

0

3

5

1

2

Hodnoty jsou 0–5. Připravím pole četností count délky 6.

hodnota *0* *1* *2* *3* *4* *5*

počet *0* *0* *0* *0* *0* *0*

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 20 Vyhledávání, oč jde, zákl. pojmy, rozdíl mezi lieárním a binárním vyhledáváním

Vyhledávání = zjistit, jestli v množině dat je hledaný **klíč**, a vrátit jeho pozici (jinak „nenalezeno“). **Lineární** vyhledávání prochází prvky jeden po druhém, O(n), a funguje na čemkoli. **Binární** vyhledávání půlí interval, O(log n), ale potřebuje **seřazená** data.

- **Pojmy**: klíč (podle čeho hledám), záznam (data u klíče), prohledávaný prostor (pole, strom, tabulka…), úspěšné × neúspěšné hledání, statický × dynamický prostor (jestli se data mění).
- **Rozdíl**: v milionu prvků lineární vyhledávání potřebuje až 1 000 000 porovnání, binární max. 20.
- Binární nejde použít na spojový seznam, protože se nedá skočit doprostřed.
- Když budu hledat často, vyplatí se data jednou seřadit a pak hledat binárně.

**Lineární vyhledávání** krok 1 / 12

10

5

18

11

14

22

7

29

17

22

Hledám 31, procházím postupně od začátku.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 21 Binární a interpolační vyhledávání

**Binární** vyhledávání porovná klíč s **prostředním** prvkem a pokračuje jen v levé, nebo pravé půlce. Každý krok zahodí polovinu dat, O(log n). **Interpolační** vyhledávání **odhadne pozici podle hodnoty** (jako když „zebru“ hledáš ve slovníku až na konci). Na rovnoměrných datech je to O(log log n), na nerovnoměrných až O(n).

- Obě potřebují seřazené pole.
- Interpolační odhad: `pos = L + (k − a[L]) · (R − L) / (a[R] − a[L])`.
- Interpolační selže na datech jako \[1, 2, …, 9, 1000\]: jedna velká hodnota zkreslí odhad a hledání se zpomalí na lineární.

**Binární vyhledávání** krok 1 / 3

4

11

14

21

22

24

27

31

38

39

41

43

45

52

59

Hledám 31 v seřazeném poli půlením intervalu.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

**Interpolační vyhledávání** krok 1 / 3

4

7

11

15

19

22

25

29

33

37

40

43

46

50

53

Hledám 11. Data jsou rovnoměrná, pozici odhadnu podle hodnoty.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 22 Binární vyhledávací stromy - vlastnosti, metody procházení, vkládání a odstranění prvku

V binárním vyhledávacím stromu má každý uzel **vlevo jen menší** a **vpravo jen větší** klíče. Hledání, vkládání i mazání trvá tolik, jak je strom vysoký: vyvážený O(log n), zdegenerovaný (vypadá jako seznam) O(n).

### Procházení

- **Preorder**: kořen, levý, pravý.
- **Inorder**: levý, kořen, pravý. Vrátí klíče **seřazené**: 1 3 4 6 7 8 10 13 14.
- **Postorder**: levý, pravý, kořen.
- **Do šířky**: po patrech.

### Vkládání

Jdu od kořene: menší doleva, větší doprava. Nový prvek je vždycky **nový list** na místě, kde jsem skončil.

### Odstranění, 3 případy

1. **List**: prostě ho smažu.
2. **Jeden potomek**: uzel nahradím jeho potomkem.
3. **Dva potomci**: hodnotu nahradím **následníkem** (nejmenší prvek v pravém podstromu) a smažu následníka.

## 23 Vyvažování stromů - co to je, proč to je, co je bal a rotace

Když do BVS vkládám seřazená data, strom se zdegeneruje na „seznam“ a operace jsou O(n). **Vyvažování** udržuje strom nízký (O(log n)) pomocí **rotací** po každém vložení a smazání. U AVL stromu je **bal = výška levého − výška pravého podstromu** a musí být **−1, 0, nebo +1**.

- Když bal vyjde **+2 nebo −2**, strom je nevyvážený a provede se rotace.
- **Rotace** přeskupí 3 uzly tak, že strom zůstane správně seřazený, ale bude nižší.
- **Jednoduchá rotace** (LL → pravá, RR → levá), když znaménko uzlu a potomka je stejné.
- **Dvojitá rotace** (LR, RL), když jsou znaménka různá.

LL (stejná znaménka)

→

pravá rotace

LR (různá znaménka)

→

levá + pravá rotace

Číslo vpravo nahoře u uzlu je bal.

## 24 Hashování - základní terminologie, princip, asociativní a adresní vyhledávání, hašovací funkce + kolize

Hašování **spočítá adresu přímo z klíče** hašovací funkcí: `index = h(klíč)`. Hledání tak trvá průměrně O(1). Když dva různé klíče dostanou stejnou adresu, je to **kolize**. Kolize se nedají vyloučit, dají se jen řešit.

- **Asociativní vyhledávání**: hledám **porovnáváním** klíčů (lineárně, binárně, ve stromu). Nejlépe O(log n).
- **Adresní vyhledávání**: adresu **spočítám** z klíče (hašování), průměrně O(1).
- **Pojmy**: hašovací tabulka (pole o velikosti m), hašovací funkce h, kolize, synonyma (klíče se stejnou adresou), faktor naplnění α = n / m (jak je tabulka plná).
- **Dobrá hašovací funkce**: rychlá, pro stejný klíč dá vždy stejný výsledek, rozhazuje klíče rovnoměrně po celé tabulce.
- **Příklad**: `h(k) = k mod m`, kde m je ideálně prvočíslo.

## 25 Zřetězené hashování, otevřené hashování, linear probing, double hashing - principy, výhody/nevýhody atd.

Dva způsoby řešení kolizí. **Zřetězené**: na každé adrese je **seznam** a kolidující prvek se do něj přidá. **Otevřené**: prvky jsou **přímo v tabulce** a při kolizi se hledá další volné místo, buď o 1 dál (**linear probing**), nebo o krok spočítaný druhou funkcí (**double hashing**).

Příklad: vkládám 1, 5, 21, 10, 7.

### Zřetězené hašování

h(k) = k mod 3

| 0 | 21 |
| --- | --- |
| 1 | 1 → 10 → 7 |
| 2 | 5 |

- \+ tabulka se nikdy „nezaplní“, snadné mazání
- − paměť navíc na seznamy

### Linear probing

obsazeno → zkus o 1 dál (m = 5)

5 1 21 10 7

- \+ jednoduché a rychlé
- − vznikají **shluky** obsazených míst a hledání se zpomaluje

### Double hashing

obsazeno → skoč o krok h₂(k) (tady 3)

5 1 7 10 21

- \+ skoro žádné shluky, každý klíč skáče jinak
- − počítá se druhá funkce. Krok nesmí být 0 a musí být nesoudělný s velikostí tabulky.

U otevřeného hašování musí tabulka mít volná místa (α \< 1). Prázdné místo při hledání znamená, že klíč v tabulce není.

## 26 Prohledávání řetězců - terminologie, princip, přirozené prohledávání, KMP, chybová funkce

V **textu T** (délka n) hledám **vzor P** (délka m). **Přirozené** hledání přiloží vzor na každou pozici a porovnává zleva, při neshodě posune vzor o 1. Nejhůř to je O(m · n). **KMP** se v textu **nikdy nevrací**: při neshodě posune vzor podle předem spočítané **chybové funkce**, takže je O(n + m).

- **Pojmy**: abeceda (možné znaky), prefix (začátek řetězce), suffix (konec řetězce), okraj (část, která je zároveň prefixem i suffixem: v „abaaba“ je to „aba“).
- **Přirozené hledání** zapomíná, co už porovnalo, a po neshodě začíná znovu.
- **Chybová funkce F(k)** = délka nejdelšího okraje začátku vzoru P\[0..k\]. Říká, kolik znaků se nemusí znovu porovnávat.

Chybová funkce pro vzor:

| k | 0 | 1 | 2 | 3 | 4 | 5 |
| --- | --- | --- | --- | --- | --- | --- |
| P\[k\] | **a** | **b** | **a** | **a** | **b** | **a** |
| F(k) | 0 | 0 | 1 | 1 | 2 | 3 |
| okraj | ε | ε | a | a | ab | aba |

Při neshodě na P\[q\] se položí q ← F(q − 1).

## 27 Prohledávání řetězců - Boyer-Moore, Rabin-Karp - princip, srovnání

**Boyer-Moore** porovnává vzor **od konce**. Když narazí na znak, který ve vzoru vůbec není, **přeskočí celou délku vzoru**, takže čte jen zlomek textu. **Rabin-Karp** neporovnává znaky, ale **hashe** okna a vzoru. Při shodě hashů ještě ověří znaky, protože může jít o kolizi.

### Boyer-Moore

- Tabulka **last(x)** = kde je znak x ve vzoru naposledy (−1, když tam není).
- Posun při neshodě: `max(1, j − last(x))`.
- Nejrychlejší pro běžný text (velká abeceda). Na binárních datech ztrácí výhodu.

Tabulka last() pro vzor:

| x | **a** | **b** | **c** | **jiný** |
| --- | --- | --- | --- | --- |
| last(x) | 4 | 5 | 3 | −1 |

Posun při neshodě na P\[j\] se znakem x: max(1, j − last(x)). Pro znak, který ve vzoru není, je to j + 1.

### Rabin-Karp

- Hash okna se při posunu přepočítá rychle, O(1) (rolling hash).
- Různé hashe = řetězce určitě nejsou stejné.
- Umí hledat **víc vzorů naráz**, proto se hodí na hledání plagiátů.

### Srovnání

|  | Typicky | Nejhůř |
| --- | --- | --- |
| Přirozené | O(n) | O(m·n) |
| KMP | O(n) | O(n+m) |
| Boyer-Moore | O(n/m) | O(m·n) |
| Rabin-Karp | O(n+m) | O(m·n) |

## 28 Popište princip RadixSort a DropSort

**RadixSort** řadí čísla **postupně podle číslic**: nejdřív podle jednotek, pak desítek, pak stovek. V každém kole je rozhodí do přihrádek 0–9 a sesbírá zleva doprava. **DropSort** projde pole jednou a každý prvek, který je menší než poslední ponechaný, **zahodí**. Výsledek je seřazený, ale chybí v něm data.

### RadixSort

- Pořadí v přihrádce se nesmí změnit (musí být stabilní), jinak by se rozbilo řazení z předchozích kol.
- d = počet číslic, b = počet přihrádek (10).

Čas: **O(d · (n + b))** Paměť: **O(n + b)** Stabilní: **ano** Přirozený: **–**

**RadixSort (LSD)** krok 1 / 29

360

188

781

148

469

895

803

630

Výchozí pole. Řadím podle číslic od nejnižší (LSD), přihrádky 0–9.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### DropSort

- Vtip mezi sorty („StalinSort“). Rychlý, ale **ztrácí data**.

Čas: **O(n)** Paměť: **O(1)** Stabilní: **ano** Přirozený: **–**

**DropSort** krok 1 / 12

29

9

29

16

23

14

7

30

2

17

Jdu zleva. Prvek ≥ poslednímu ponechanému nechám, menší zahodím.

výstup *prázdné*

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 29 Popište princip BucketSort a SpaghettiSort

**BucketSort** rozdělí rozsah hodnot na **přihrádky** (např. 0–19, 20–39…), prvky do nich rozhází, každou přihrádku seřadí a spojí je za sebe. **SpaghettiSort** je myšlenkový pokus: každé číslo je špageta dané délky, svazek postavím na stůl a rukou shora opakovaně vytáhnu **nejvyšší**.

### BucketSort

- Když jsou data rovnoměrná, je v každé přihrádce jen pár prvků a sort je rychlý.
- Když všechno spadne do jedné přihrádky, je to O(n²).

Čas: **O(n + m)**, nejhůř O(n²) Paměť: **O(n + m)** Stabilní: **ano** Přirozený: **–**

**BucketSort** krok 1 / 15

42

78

81

84

51

24

39

36

52

10

Rozsah 0–99 rozdělím na 5 přihrádek po 20.

0–19 *prázdné*

20–39 *prázdné*

40–59 *prázdné*

60–79 *prázdné*

80–99 *prázdné*

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

### SpaghettiSort

- Ve skutečném světě „O(n)“, protože ruka najde nejvyšší špagetu naráz.
- Počítač to neumí, musí porovnávat, takže se tam rychleji než n log n nedostane.

**SpaghettiSort** krok 1 / 18

23

30

3

20

16

6

29

4

Každé číslo je špageta dané délky. Svazek postavím na stůl.

výstup *prázdné*

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

## 30 Popište princip TimSort a IntroSort

Oba kombinují víc sortů. **TimSort** = **MergeSort + InsertSort**: najde v datech už seřazené úseky (**běhy**), krátké běhy dorovná InsertSortem a běhy slije. Používá ho Python a Java. **IntroSort** = **QuickSort**, který hlídá hloubku rekurze: když je moc hluboká, přepne na **HeapSort**, a malé kousky dořeší **InsertSortem**. Používá ho C++.

### TimSort

- Klesající běh otočí, rostoucí nechá.
- Na seřazených datech je hotový za jeden průchod.

Čas: **O(n log n)**, nejlépe O(n) Paměť: **O(n)** Stabilní: **ano** Přirozený: **ano**

**TimSort** krok 1 / 90

1

5

10

20

20

17

17

6

12

17

4

16

24

5

Hledám přirozené běhy (seřazené úseky). minrun = 4.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

V ukázce má minimální běh 4 prvky, ve skutečnosti 32–64.

### IntroSort

- Díky přepnutí na HeapSort nikdy nespadne do O(n²) jako obyčejný QuickSort.

Čas: **O(n log n)** vždy Paměť: **O(log n)** Stabilní: **ne** Přirozený: **ne**

**IntroSort** krok 1 / 108

19

7

23

7

32

6

2

33

30

8

20

30

31

35

27

22

24

32

QuickSort s hlídáním hloubky. Pro ukázku limit hloubky 2 (v praxi 2·log₂ n), úseky do 4 prvků dořeší InsertSort.

Rychlost

porovnávám prohazuji / přesouvám pivot / aktuální seřazená část na konečném místě

V ukázce je limit hloubky jen 2, aby bylo vidět všechny tři části.