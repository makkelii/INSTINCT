# INSTINCT v0.5.0 — Sound families

Ensimmäinen alkuperäinen, offline-toimiva syntetisaattoriprojekti Windows x64:lle ja FL Studiolle.
C++20 · JUCE 8.0.6 · VST3 · Standalone · CMake.

**v0.5.0:** 40 uutta erikseen suunniteltua Styles-pankin presettiä eli kahdeksan uutta jokaiseen kategoriaan. Yhteensä 155 soundia (31/kategoria). Uusi `style`-parametri on erillinen pankkivalinta, joten vanhat Original- ja Classic-parametrialueet eivät muutu. Vanhat tilat ilman style-parametria palautetaan style=0. Neljän makron ja Sepon interaktiivinen käyttöliittymä säilyvät.

| Bass | Lead | Keys | Pad | Pluck |
|---|---|---|---|---|
| Fingerstyle Bass | Silk Mono | Tine Electric | Analog Blanket | Nylon String |
| Picked Electric | Air Flute | Reed Electric | Glass Aurora | Steel Pluck |
| Palm Muted | Laser Pulse | Tonewheel | Choir Mist | Kalimba |
| Upright Wood | Festival Saw | Church Pipes | Dark Drone | Marimba |
| Pure Sub | Radio Voice | Clavi Funk | Cinematic Strings | Crystal Bell |
| Crunch 808 | Digital Bite | Honky Tines | Air Bed | Harp Drop |
| Reese Engine | Hollow Reed | Toy Piano | Dusty VHS | Neon Stab |
| FM Growl | Retro Octave | Dream Keys | Horizon Brass | Bubble Pop |

Uusia DSP-malleja ovat murto-osan viiveeseen perustuva näppäillyn kielen takaisinkytkentämalli, mallinnettu mallet/iskusoitin, drawbar-harmoniset, kaksi formanttiresonanssia, hengityskohina ja vahvempi särö. Ne ovat alkuperäisiä synteettisiä tulkintoja, eivät oikeiden soittimien äänitteitä tai täsmällisiä emulaatioita. Generate suosii uusia soundiperheitä (68 % Styles, noin 19 % Classics, loput Originals); Variation säilyttää perheen. String-puskurit allokoidaan prepare-vaiheessa, ei nuottitapahtumissa.

**v0.4.0:** neljä makroa suoraan Sepon kuvassa: Tone ja Motion silmissä, Shape kaulapannan soljessa ja Space pannan riipuksessa. Nenä on toinen Generate-painike; Seppo räpäyttää silmiään uuden soundin generoinnin merkiksi. Yhtenäinen paperitausta, kompakti yläpalkki ja koko leveydellä näkyvä koskettimisto. Edellinen DSP-moottori, 115 presettiä ja kaikki VST3-parametrit säilyvät.

**v0.3.0:** neljä suoritusmakroa: Tone ja Motion ovat Sepon interaktiiviset silmät, Shape ja Space paneelin säätimiä. Silmän aukeaminen seuraa makron arvoa. Generaattori painottaa klassikoita ja pitää Variations-toiminnon lähellä reseptin lähtökohtaa. Alkuperäiset 11 VST3-parametria ja niiden ID:t säilyvät.

**v0.2.0:** 15 käsin määriteltyä klassikkosoundia, 100 alkuperäistä soundia, uudistettu muste-/paperi-tyylinen editori ja Seppo-maskotti. Windows-build ajetaan repositoryn Actionsissa. v0.1.0 on rakennettu onnistuneesti ja käyttäjä on kokeillut sitä.

| Bass | Lead | Keys | Pad | Pluck |
|---|---|---|---|---|
| 808 Sub | West Coast Whistle | FM Electric Piano | Vintage Strings | FM Bell |
| Acid Line | Super Saw | House Organ | Analog Dream | Euro Pluck |
| Mini Bass | Arcade Pulse | Poly Brass | Digital Halo | Mallet Keys |

Nämä ovat alkuperäisiä klassisten synteesitekniikoiden tulkintoja, eivät kopioituja äänitteitä tai täsmällisiä jäljitelmiä kaupallisista preseteistä. Klassikot ovat kunkin kategorian preset-valikon yläosassa. Uusi erillinen Classic preset -parametri säilyttää alkuperäisen Patch-parametrin 0–19 alueen. Vanha tila ilman classic-parametria palautetaan alkuperäiseen pankkiin. Yhteensopivuus oikeissa vanhoissa FL-projekteissa on vielä testattava.

Uudet DSP-ominaisuudet: moduloitava TPT-resonanssisuodin, nuotin alun pitch sweep, vaimeneva velocityyn reagoiva vaihemodulaatio säädettävällä taajuussuhteella, ylimääräinen harmoninen oskillaattori ja vaihe-reset. Seppo-grafiikka on upotettu binääriin, joten ulkoista kuvatiedostoa ei tarvita.

Uuden version lataus: Actions → Windows VST3 → uusin onnistunut ajo → Artifacts → INSTINCT-Windows-x64. Paketti sisältää VST3:n ja Standalonen.

## 1. Nopein tapa saada VST3: GitHub Actions

1. Pura ZIP. Avaa GitHubissa uusi **private** repository (esim. `instinct-synth`).
2. Siirrä kaikki tämän projektin tiedostot (myös piilotettu `.github`-hakemisto) repositorion juureen. Juureen tulee `CMakeLists.txt`, `Source/`, `Tests/`, `.github/`.
   Git Bash -vaihtoehto projektikansiossa:
   ```bash
   git init
   git add .
   git commit -m "Initial INSTINCT v0.1.0"
   git branch -M main
   git remote add origin https://github.com/OMA-KAYTTAJA/instinct-synth.git
   git push -u origin main
   ```
3. GitHubin **Actions → Windows VST3** käynnistyy pushista. Tarvittaessa **Run workflow**.
4. Odota vihreää tulosta. Työn lopussa **Artifacts → INSTINCT-Windows-x64**. Lataa ja pura ZIP.
5. Kopioi koko `INSTINCT.vst3`-kansio (ei vain sen sisältämää DLL-tiedostoa) Windowsissa polkuun:
   `C:\Program Files\Common Files\VST3\`
   Järjestelmä voi pyytää järjestelmänvalvojan oikeutta.
6. FL Studio: **Options → Manage plugins → Find installed plugins**. Etsi INSTINCT, merkitse suosikiksi ja avaa instrumenttina Channel Rackiin.

Workflow on repositoriossa; v0.5:n ajon tila näkyy Actions-välilehdellä. Jos build epäonnistuu, avaa epäonnistuneen vaiheen loki ja lähetä ensimmäinen varsinainen virhe.

## 2. Kääntäminen omalla Windows-koneella

Asenna Visual Studio 2022 (Desktop development with C++ -työkuorma, MSVC x64, Windows SDK), Git ja CMake 3.22 tai uudempi. Avaa Developer PowerShell projektin juuressa.

```powershell
cmake -S . -B build -A x64
cmake --build build --config Release --parallel 2
ctest --test-dir build -C Release --output-on-failure
```

Normaalisti CMake noutaa JUCE 8.0.6:n automaattisesti. Jos JUCE on jo paikallinen lähdekoodikopio:
```powershell
cmake -S . -B build -A x64 -DJUCE_SOURCE_DIR=C:/dev/JUCE
```

Tulokset:
- `build/INSTINCT_artefacts/Release/VST3/INSTINCT.vst3`
- `build/INSTINCT_artefacts/Release/Standalone/INSTINCT.exe`

Älä kopioi debug-buildia päivittäiseen käyttöön. Release-build on huomattavasti nopeampi.

## 3. Soittaminen ja soundien luominen

Valitse Bass, Lead, Keys, Pad tai Pluck. Yläpalkin valikko näyttää kategorian 20 alkuperäistä, kolme klassikkosoundia ja kahdeksan uutta Styles-soundia. Käytä MIDI:tä, DAW:n piano rollia tai käyttöliittymän koskettimistoa.

| Säädin | Toteutus |
|---|---|
| Tone (vasen silmä) | Brightness + käänteisesti Warmth, tummasta ja pehmeästä kirkkaaseen |
| Motion (oikea silmä) | Movement + maltillisesti Texture, staattisesta elävään |
| Shape (kaulapannan solki) | Punch: envelope, iskevyys ja transientti |
| Space (pannan riipus) | Tilavaikutelma, chorus, delay ja reverb |

- Silmiä ja kaulapannan säätimiä säädetään hiirellä vetämällä, kuten tavallista rotary-säädintä. Kaksiklikkaus palauttaa keskiasentoon.
- **Generate** tai Sepon nenän klikkaus valitsee eri reseptin nykyisestä kategoriasta. Klassikot saavat suuremman painoarvon. **Variation** pitää reseptin samana ja muuntelee sen neljää musiikillista makroa reseptikohtaisissa rajoissa. Toistuva arpominen ei aja arvoja järjestelmällisesti ääripäihin.
- **Locks** avaa neljän makron lukitusvalikon; lukitus säilyttää makron ohjaamien raakaparametrien arvot. Reseptin vaihto voi silti vaikuttaa soundin luonteeseen.
- **Undo** palauttaa viimeksi tehdyn preset-, generaattori- tai makromuutoksen (64 askelta editorin ollessa auki).
- Kaikki 11 vanhaa host-parametria säilyvät; Style preset on 12. parametri. Output ja Glide ovat edelleen DAW:n automaatioparametreina, vaikka niitä ei näytetä editorissa. Tone ja Motion ovat suhteellisia makroja: myös aiemmat manuaaliset asetukset säilyvät. Projektitallennuksen yhteensopivuus oikeissa FL-projekteissa on vielä varmistettava.
- Muutetut presetit eivät vielä muodosta erillistä käyttäjäpreset-pankkia. Lukot ja undo-historia eivät tallennu projektiin.

100 alkuperäistä tehdaslähtösoundia (5 × 20) on luotu viidestä suunnitellusta reseptiperheestä deterministisillä variaatioilla; ne eivät ole 100 erikseen korvakuulolla viimeisteltyä preset-tiedostoa. Lisäksi 15 klassikkosoundia on määritelty erillisin DSP-reseptein. Generaattori on sääntöpohjainen, ei neuroverkko, eikä vaadi verkkoyhteyttä.

## 4. Arkkitehtuuri

```
MIDI / piano roll         APVTS: host automation + state
       │                   │
       ▼                   ▼
  InstinctProcessor ── Patch / Recipe / Generator
       │
       ▼
  Engine: 16 voices
  ├─ 4-shape mipmapped wavetable oscillator
  ├─ stereo detuned oscillator pair + sub oscillator
  ├─ phase modulation + noise + drift
  ├─ ADSR + two-stage low-pass + soft saturation
  └─ envelope-aware polyphonic gain scaling
       │
       ▼
  chorus → tempo ping-pong delay → 4-line damped reverb
       │
       ▼
  output level → soft ceiling → stereo out
```

| Tiedosto | Vastuu |
|---|---|
| Source/Engine.h | JUCE-riippumaton DSP, 155 reseptiä ja Generaattori |
| Source/PluginProcessor.h/.cpp | MIDI, host-parametrit, automaatio, tilan tallennus, mittari |
| Source/PluginEditor.h/.cpp | Alkuperäinen skaalautuva JUCE-käyttöliittymä, live-aaltomuoto, makrot, lukot, Undo |
| Tests/EngineTests.cpp | DSP-testit sekä WAV-esimerkin renderöinti |
| CMakeLists.txt | JUCE-versio, VST3/Standalone, DSP-testit |
| .github/workflows/windows.yml | Windows x64 -build, testit ja pakkaus |

DSP:llä on etukäteen allokoidut viivepuskurit ja 16 pysyvää voice-paikkaa, eikä Engine::next allokoi muistia. Makrot ja output-taso pehmennetään 25 ms:n aikavakiolla. MIDI-reititys käsittelee tapahtumat blokkien sisällä niiden näytepositioissa. Säveltaivutus ±2 puolisävelaskelta, sustain ja all-notes-off ovat mukana. Vaihdettu resepti koskee seuraavia nuotteja, jotta jo soiva ääni ei vaihdu äkkiä toiseen reseptiin. UI:n mittari käyttää atomisia näytearvoja.

## 5. Testaus

Tässä työssä:
- 155 presetin testirenderöinti: kaikki äänessä, kaikki näytteet äärellisiä.
- Generaattorin rajat, determinismi, lukitut makrot sekä Variationin reseptin säilyminen.
- 32 MIDI note-on -tapahtuman voice-stealing, pitch bend, sustain, nopeat makromuutokset; 44,1/48/96 kHz.
- Release- ja efektihäntien vaimeneminen.
- AddressSanitizer ja UndefinedBehaviorSanitizer: ei havaittuja ongelmia. LeakSanitizer ei toimi tässä ympäristössä ja poistettiin käytöstä.
- PluginProcessor.cpp ja PluginEditor.cpp: C++20-syntaksitarkastus todellisilla JUCE 8.0.6:n headereilla läpäisty.
- Tarkat tulokset Tests/-kansiossa.

DSP-testi ilman JUCEa:
```powershell
cmake -S . -B build-dsp -DINSTINCT_BUILD_PLUGIN=OFF
cmake --build build-dsp --config Release
ctest --test-dir build-dsp -C Release --output-on-failure
```

Vaihtoehto GCC:llä:
```bash
g++ -std=c++20 -O3 -Wall -Wextra -Wpedantic -I Source Tests/EngineTests.cpp -o instinct-tests
./instinct-tests
./instinct-tests INSTINCT-demo.wav
```

WAV-esimerkissä kuuluu viisi 5 sekunnin jaksoa järjestyksessä Bass, Lead, Keys, Pad, Pluck. Se on suoraan DSP-moottorista renderöity stereo-PCM, 44,1 kHz/16 bit, eikä ulkoisesti miksattu tai masteroitu.

### Ensimmäinen FL Studio -hyväksyntätesti

- [ ] VST3-scan ja avaaminen ilman virheitä, oikea instrumenttiluokka.
- [ ] Avaus 44,1/48 kHz, bufferit 64/128/256/512.
- [ ] MIDI, koskettimisto, sustain, pitch bend ja arpeggiot soivat oikein.
- [ ] Kaikki kategoriat, makrot, Generate, Variation, Lock ja Undo.
- [ ] DAW-automaatio sekä projektin tallennus ja uudelleenavaus.
- [ ] UI:n skaalaus, fontit, kaikki labelit ja koskettimisto.
- [ ] FL:n suorituskykymittari 16 äänen maksimikuormalla, ei pops/clicks-ääniä.
- [ ] Kuuntelu samplereiden tai kaupallisten synien rinnalla samalla äänenvoimakkuudella.
- [ ] Pluginval, jos mahdollista, ennen julkaisua.

### Rajat / seuraava kehityskierros

v0.5:n Windows-buildin, FL Studio -testin ja GUI:n visuaalisen renderöintitarkastuksen tila varmistetaan uusimmasta Actions-ajosta ja käyttäjän DAW-testistä. Ei vielä mitattua DAW-latenssia/CPU-kuormaa, käyttäjäpreset-kirjastoa, preset-morphia, ulkoisen wavetablen tuontia, täyttä FM-matriisia eikä monofonista legato-tilaa. Glide toimii nykyisessä polyfonisessa toteutuksessa kanavan edellisestä nuotista. Mipmapped taulukot rajoittavat staattisten oskillaattorien harmonisia; vaihemodulaatio ja saturaatio voivat silti aiheuttaa aliasointia, eikä v0.5 sisällä oversamplingia. Gain-kompensaatio on heuristinen, ei loudness-normitus. Voice stealingin lyhyt pehmennys ei takaa kaikissa tilanteissa täysin naksutonta toimintaa. Makrojen ja preset-reseptien valinnassa painotetaan modernia hiphop-, trap-, pop- ja R&B-tuotantoa. Lopullinen äänenlaatu ja käyttöliittymä on arvioitava korvalla ja oikeassa DAW:ssa.

## 6. Lisenssi ja julkaisu

JUCE on ulkoinen riippuvuus, jota ei toimiteta ZIPissä. Tarkista JUCE 8.0.6:n mukana tuleva lisenssi ja käyttötarkoitukseen soveltuva JUCE-lisenssi ennen jakelua, etenkin kaupallista tai suljettua tuotetta varten. VST3 SDK:n ja muiden riippuvuuksien ehdot on myös tarkistettava. INSTINCT on työnimi, jonka tavaramerkkien saatavuutta ei ole tutkittu. Tässä vaiheessa suositellaan yksityistä repoa ja omaa testausta.
