Tento program generuje trajektórie Wienerovho procesu a trajektórie Itôových procesov z úloh 18.3.2, 18.3.3 a 18.3.4 zo skrípt.

Hlavné funkcie generujúce trajektórie Itôových procesov sa nachádzajú v súbore "ViewerWidget.cpp".
Funkcia na generovanie trajektórie Wienerovho procesu sa nazýva "drawWienerPaths".
Funkcia pre zadanie 18.3.2 sa nazýva "drawRotatingLineItoPaths".
Funkcia pre zadanie 18.3.3 sa nazýva "drawMovingLineAngleItoPaths".
Funkcia pre zadanie 18.3.4 sa nazýva "drawGrowingCircleItoPaths".

Funkcie obsahujú pomerne veľa „balastu“, ktorý je potrebný na správne zobrazenie trajektórií na obrazovke;
kód súvisiaci s výpočtom prírastkov Itôových procesov sa nachádza na začiatku funkcií.

Úloha 18.3.2: V rovine uvažujme priamku prechádzajúcu bodom (0,0), ktorá sa okolo tohto bodu otáča konštantnou uhlovou rýchlosťou v protismere hodinových ručičiek. Predstavme si, že kapiláru, v ktorej prebieha brownovský pohyb peľového zrnka, uložíme na túto rotujúcu priamku tak, že bod s nulovou súradnicou na kapiláre stotožníme s bodom (0,0). Za takejto situácie je x-ová súradnica peľového zrnka ako funkcia času itôovský proces– dokážte to a vyjadrite volatilitu a drift tohto procesu. 

Úloha 18.3.3: Uvažujme priamku rovnobežnú s osou y, ktorá sa posúva jednotkovou rýchlosťou v kladnom smere osi x a to tak, že v čase 0 táto priamka pretína x-ovú os v bode (1,0). Predstavme si, že kapiláru, v korej prebieha brownovský pohyb peľového zrnka, uložíme na túto pohybujúcu sa priamku tak, že bod s nulovou súradnicou na kapiláre bude neustále ležať na x-ovej osi. Polpriamka spájajúca peľové zrniečko s počiatkom súradnicového systému zviera s x-ovou osou uhol, označme ho φ. Závíslosť uhla φ od času je itôovský stoachastický proces– dokážte to a vyjadrite jeho volatilitu a drift. 

Úloha 18.3.4: V rovine uvažujme kružnicu so stredom v bode (0,0), ktorej polomer rastie jednotkovou rýchlosťou. Predstavme si, že kapilára v ktorej prebieha brownovský pohyb peľového zrnka je neustále navinutá na túto kružnicu a síce tak, že bod s nulovou súradnicou na kapiláre leží neustále na x-ovej osi. Navyše predpokladajme, že v pozdĺžnom smere je kapilára rigidná, čiže nemožno ju v tomto smere natiahnuť ani zmraštiť. Pretože sa obvod kružnice neustále zväčšuje, kapilára musí po jej obvode kĺzať. Úsečka spájajúca bod (0,0) a peľové zrnko zviera s osou x uhol, označme ho φ. Uhol φ ako funkcia času je itôovský proces– dokážte to a vyjadrite volatilitu a drift tohto procesu.