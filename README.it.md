# Homeland Remaster

[English](README.md)

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)

Un remaster di **Homeland: The Stone of Night** (DragonLore, 2000, pubblicato da Spiderweb Software), il
gioco di ruolo fantasy in tempo reale di Steven J. Morris. Funziona su Windows 10 e 11 alla risoluzione
nativa dello schermo, con grafica HD, movimento fluido, traduzione italiana completa, contenuti nuovi e
molti difetti corretti, e si gioca tutta la storia originale dall'inizio alla fine.

![Un dialogo all'inizio del gioco](docs/screenshot-talk.png)

## Grazie a Steven J. Morris

Questo remaster esiste perché **Steven J. Morris**, l'autore di Homeland, ci ha gentilmente dato il codice
sorgente originale del gioco e ci ha permesso di farne quello che vogliamo. Tutto qui è costruito dai suoi
sorgenti: niente decompilazione, niente congetture. Grazie, Steve!

## Il gioco

Sei Korr, giovane bracciante del villaggio di Whitewater, con il tuo cane Kaleb al fianco. L'offerta di
lavoro di una donna misteriosa ti trascina in un'avventura in sei capitoli: la Pietra della Notte, le
quattro prove degli elementi di Lauriston, la Cittadella della Luce, il nord ghiacciato, il deserto dei
Venti e l'Isola dei Morti. I combattimenti sono in tempo reale con pausa, la magia si compone con le
sillabe dei quattro elementi e il mondo è pieno di persone con cui parlare, libri da leggere e segreti da
scoprire.

Il gioco originale uscì nel 2000 per Windows 95/98 e da anni è difficile da avviare: vuole 640x480 a
schermo intero, DirectDraw a 16 bit, un installatore dell'epoca dei CD e il registro di sistema.

| | | |
| --- | --- | --- |
| ![Schermata del titolo](docs/screenshot-title.png) | ![Whitewater](docs/screenshot-town.png) | ![Le Profondità](docs/screenshot-depths.png) |

## Scaricare e giocare

1. Scarica `Homeland-Remaster.zip` dall'[ultima versione](../../releases/latest).
2. Estrailo dove vuoi (nessuna installazione, niente viene scritto fuori dalla cartella).
3. Avvia `Homeland Remaster.exe`. La finestra iniziale sceglie lingua, schermo, scala, grafica HD e difficoltà;
   spunta "Non chiedere più" per saltarla le volte successive (tieni premuto Maiusc all'avvio per
   rivederla).

Il manuale completo è nella cartella: `Manuale.html` (italiano) e `Manual.html` (inglese).

## Le novità

**Schermo e grafica**
- Risoluzione nativa, anche widescreen, con ingrandimento nitido a multipli interi; la scala decide
  quanta mappa vedi. Le finestre (dialoghi, inventari, commercio) si aprono al centro della mappa.
- Grafica HD: personaggi, mostri, oggetti, pavimenti, muri, ritratti, icone, finestre e scritte al doppio
  della risoluzione originale, ingranditi con Real-ESRGAN e riportati ai colori originali. La grafica
  originale è a un clic.
- Fino a 60 fotogrammi al secondo al passo con lo schermo (l'originale ne disegnava 16), con il gioco
  che va esattamente alla velocità originale.

**Giocare**
- Traduzione italiana completa: dialoghi, libri, missioni, diario, interfaccia e scritte nelle immagini.
  L'inglese è il testo originale.
- Diario delle missioni (J): quello che hai scoperto e le missioni ricevute, regione per regione.
- Mappa del mondo (M): tutti i luoghi visti dal gruppo.
- Salvataggio automatico a ogni cambio di mappa, salvataggi con luogo e data, livelli di difficoltà
  (facile, normale, difficile), tasto di velocità rapida (V), risposte con i tasti numerici, rotella del
  mouse, tasti configurabili.

**Contenuti nuovi**
- Le Profondità: un generatore di sotterranei che gli sviluppatori avevano lasciato inutilizzato ora
  porta, dalle Catacombe di Lauriston, a un labirinto senza fine che cambia a ogni visita, con un
  guardiano ogni cinque livelli e quattro oggetti unici.
- Una nuova missione: Maela e il diario di mastro Odran.
- 27 incantesimi che avevano un nome nel gioco ma non erano mai stati scritti ora funzionano, e si
  scoprono con la pratica.
- Quattro personaggi dei dialoghi che nessuno aveva mai messo sulla mappa ora ci sono; compagni e
  cittadini hanno più cose da dire.
- L'editor dei mondi degli sviluppatori, nascosto nel gioco, si apre con F12 (`Editor=1`).

**Difetti corretti**
- I mondi del vulcano e la terra del Guardiano alla fine del gioco non chiudono più il gioco (caricando un
  demone il gioco scriveva invece di leggere).
- Gli incantesimi restano attivi dopo il caricamento; Pietrificazione, Telecinesi, armatura magica,
  protezione dalla magia e Percezione mentale funzionano come previsto; le persone spostate non spariscono
  più al salvataggio successivo; Esc durante un filmato non chiude più il gioco; corretti altri difetti
  che potevano rovinare un salvataggio o chiudere il gioco.
- I filmati (Cinepak) sono decodificati dal gioco stesso: nessun codec da installare, anche nella
  versione a 64 bit.

## Impostazioni

Tutto è in `Homeland.ini` accanto al gioco; la finestra iniziale e le opzioni del gioco ne scrivono la
maggior parte. Alcune chiavi:

| Chiave | Significato |
| --- | --- |
| `Language` | `en` o `it` |
| `ScreenWidth`, `ScreenHeight`, `ScreenScale` | risoluzione e scala |
| `HDCharacters` | `1` grafica HD, `0` originale |
| `Difficulty` | `0` facile, `1` normale, `2` difficile |
| `AutoSave` | `0` disattiva il salvataggio automatico |
| `FastSpeed` | velocità del tasto V, da `2` a `4` |
| `FrameRate` | fotogrammi al secondo, da `16` (originale) a `240`, predefinito `60` |
| `Editor` | `1` permette a F12 di aprire l'editor dei mondi |
| `[Keys]` | sposta un'azione su un altro tasto, per esempio `Status=Z` |

Il manuale le elenca tutte.

## Compilare

Serve Visual Studio 2022 con il carico di lavoro per C++ desktop (MFC compreso), Python 3 con Pillow e
numpy per gli strumenti, 7-Zip per lo zip della versione.

- `build.bat` compila il gioco (`build\x64\Release\Homeland.exe`) e la finestra iniziale
  (`build\launcher\x64\Release\Homeland Remaster.exe`).
- I dati del gioco (mappe, immagini, suoni, filmati) non sono nel repository: prendi la cartella dello
  zip della versione, mettila in `run\` e copiaci il nuovo `Homeland.exe` come `HomelandRemasterGame.exe`.
- `python -I tools\lang.py build run en` e `... run it` creano script, testi dell'interfaccia, immagini
  tradotte e manuali di ogni lingua.
- `tools\make_dist.ps1` crea `dist\Homeland-Remaster.zip` da `run\` e dai file compilati, e si ferma se
  manca un file necessario.
- `tools\hdui.py` e `tools\hdsprites.py` hanno creato le immagini HD (Real-ESRGAN, eseguito sul
  processore).

Per le prove, `tools\playtest.py` avvia il gioco su un desktop nascosto con tasti e screenshot da
script, e le variabili d'ambiente `HOMELAND_*` (descritte dove i sorgenti le leggono) attivano log,
salvataggio dei fotogrammi e scorciatoie.

## Come è stato fatto

Il remaster è stato fatto da XSauroxPlayer con l'aiuto di Claude (l'IA di Anthropic) come assistente di
programmazione, lavorando sui sorgenti originali di Steven J. Morris. Ogni modifica è stata provata nel
gioco, ma non ogni riga è stata rivista a mano: se trovi un problema, apri una issue.

## Licenza

Il lavoro del remaster (modifiche, codice nuovo, strumenti, traduzioni) è sotto licenza MIT, vedi
[LICENSE](LICENSE). Il codice sorgente, la grafica, la musica e i dati originali di Homeland appartengono
a Steven J. Morris e agli altri titolari dei diritti, e sono condivisi qui con il permesso dell'autore.

## Supporto

Se ti piace questo lavoro, puoi sostenermi su Ko-fi:

[![Support me on Ko-fi](https://ko-fi.com/img/githubbutton_sm.svg)](https://ko-fi.com/xsauroxplayer)
