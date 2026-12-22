# INSTINCT v0.1.0 — Sound Explorer

Ensimmäinen alkuperäinen, offline-toimiva syntetisaattoriprojekti Windows x64:lle ja FL Studiolle.
C++20 · JUCE 8.0.6 · VST3 · Standalone · CMake.

**Tila:** DSP-moottori on käännetty ja testattu, JUCE-kääntäjän syntaksitarkastus on läpäisty. Windows-VST3-binääriä ei ole vielä rakennettu eikä ladattu FL Studioon. Tämä paketti on lähdekoodi, ei asennettava VST3.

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
4. Odota vihreää tulosta. Työn lopussa **Artifacts → INSTINCT-Windows-x64**. Lataa ja pura ulompi ZIP, sitten sen sisältämä `INSTINCT-Windows-x64.zip`.
5. Kopioi koko `INSTINCT.vst3`-kansio (ei vain sen sisältämää DLL-tiedostoa) Windowsissa polkuun:
   `C:\Program Files\Common Files\VST3\`
   Järjestelmä voi pyytää järjestelmänvalvojan oikeutta.
6. FL Studio: **Options → Manage plugins → Find installed plugins**. Etsi INSTINCT, merkitse suosikiksi ja avaa instrumenttina Channel Rackiin.

Workflow on mukana lähdekoodissa mutta sitä ei ole tässä työssä ajettu GitHubissa. Jos build epäonnistuu, avaa epäonnistuneen vaiheen loki ja lähetä ensimmäinen varsinainen virhe.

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

Valitse Bass, Lead, Keys, Pad tai Pluck. Yläpalkin valikko näyttää kategorian 20 lähtösoundia. Käytä MIDI:tä, DAW:n piano rollia tai käyttöliittymän koskettimistoa.

| Säädin | Toteutus |
|---|---|
| Warmth | Särön määrä, tummuus ja oskillaattorin harmoninen koostumus |
| Brightness | Oskillaattorimorfauksen ja alipäästösuotimen kirkkaus |
| Movement | Detune, drift, suodatin-LFO, chorus |
| Texture | Särö, kohina, vaihemodulaatio |
| Space | Chorus, temposynkattu ping-pong-delay ja algoritminen reverb |
| Punch | Attack, decay, sustain, release sekä suotimen transientti |
| Output | Lähtötaso (ei dB-asteikko) |
| Glide | Portaattoman äänenkorkeuden siirtymän määrä |

- **Generate**: valitsee eri reseptin nykyisestä kategoriasta ja muuntelee sen makroja rajatusti.
- **Variation**: pitää reseptin samana ja tekee maltillisia muutoksia makroihin.
- **Lock**: säilyttää yksittäisen makron arvon Generate-/Variation-toiminnossa. Se ei lukitse makron taustalla olevan DSP-reseptin jokaista ominaisuutta.
- **Undo**: palauttaa viimeksi generaattorilla tai presetin/kategorian valinnalla tehdyn muutoksen (enintään 64 askelta editorin ollessa auki). Ei korvaa DAW:n automaatiota tai tavallisten nuppien undo-toimintoa.
- Projektin tallennus palauttaa kaikki 10 plugin-parametria. Preset-resepti syntyy kategoriasta ja indeksistä.
- Muutetut presetit eivät vielä muodosta erillistä käyttäjäpreset-pankkia. Lukot ja undo-historia eivät tallennu projektiin.

100 tehdaslähtösoundia (5 × 20) on luotu viidestä suunnitellusta reseptiperheestä deterministisillä variaatioilla; ne eivät ole 100 erikseen korvakuulolla viimeisteltyä preset-tiedostoa. Generaattori on sääntöpohjainen, ei neuroverkko, eikä vaadi verkkoyhteyttä.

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
| Source/Engine.h | JUCE-riippumaton DSP, 100 reseptiä ja Generaattori |
| Source/PluginProcessor.h/.cpp | MIDI, host-parametrit, automaatio, tilan tallennus, mittari |
| Source/PluginEditor.h/.cpp | Alkuperäinen skaalautuva JUCE-käyttöliittymä, live-aaltomuoto, makrot, lukot, Undo |
| Tests/EngineTests.cpp | DSP-testit sekä WAV-esimerkin renderöinti |
| CMakeLists.txt | JUCE-versio, VST3/Standalone, DSP-testit |
| .github/workflows/windows.yml | Windows x64 -build, testit ja pakkaus |

DSP:llä on etukäteen allokoidut viivepuskurit ja 16 pysyvää voice-paikkaa, eikä Engine::next allokoi muistia. Makrot ja output-taso pehmennetään 25 ms:n aikavakiolla. MIDI-reititys käsittelee tapahtumat blokkien sisällä niiden näytepositioissa. Säveltaivutus ±2 puolisävelaskelta, sustain ja all-notes-off ovat mukana. Vaihdettu resepti koskee seuraavia nuotteja, jotta jo soiva ääni ei vaihdu äkkiä toiseen reseptiin. UI:n mittari käyttää atomisia näytearvoja.

## 5. Testaus

Tässä työssä:
- 100 presetin testirenderöinti: kaikki äänessä, kaikki näytteet äärellisiä.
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

Ei vielä valmista Windows-binääriä, FL Studio -testiä, GUI:n visuaalista renderöintitarkastusta, mitattua DAW-latenssia/CPU-kuormaa, käyttäjäpreset-kirjastoa, preset-morphia, ulkoisen wavetablen tuontia, täyttä FM-matriisia eikä monofonista legato-tilaa. Glide toimii nykyisessä polyfonisessa toteutuksessa kanavan edellisestä nuotista. Mipmapped taulukot rajoittavat staattisten oskillaattorien harmonisia; vaihemodulaatio ja saturaatio voivat silti aiheuttaa aliasointia, eikä v0.1 sisällä oversamplingia. Gain-kompensaatio on heuristinen, ei loudness-normitus. Voice stealingin lyhyt pehmennys ei takaa kaikissa tilanteissa täysin naksutonta toimintaa. Makrojen ja preset-reseptien valinnassa painotetaan modernia hiphop-, trap-, pop- ja R&B-tuotantoa. Lopullinen äänenlaatu ja käyttöliittymä on arvioitava korvalla ja oikeassa DAW:ssa.

## 6. Lisenssi ja julkaisu

JUCE on ulkoinen riippuvuus, jota ei toimiteta ZIPissä. Tarkista JUCE 8.0.6:n mukana tuleva lisenssi ja käyttötarkoitukseen soveltuva JUCE-lisenssi ennen jakelua, etenkin kaupallista tai suljettua tuotetta varten. VST3 SDK:n ja muiden riippuvuuksien ehdot on myös tarkistettava. INSTINCT on työnimi, jonka tavaramerkkien saatavuutta ei ole tutkittu. Tässä vaiheessa suositellaan yksityistä repoa ja omaa testausta.
