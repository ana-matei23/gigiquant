# *GigiQuant* - algoritmi financiari implementați folosind structuri clasice de date

## Descrierea proiectului
Acest proiect conține 4 task-uri structurate sub forma unor interviuri tehnice pentru poziția de manager de portofoliu la compania fictivă „GigiQuant". Proiectul folosește structuri de date fundamentale (liste, stive, cozi, arbori binari, grafuri) și algoritmi implementați în C pentru a rezolva probleme reale din domeniul financiar.

## *Cele 4 interviuri*: scop, implementare și fișiere asociate
### 1. *Sharpe Ratio*
- Evaluează performanța și riscul asumat de un portofoliu. 
- Se utilizează o listă simplu înlănțuită pentru a stoca secvențial valoarea și randamentul fiecărui portofoliu, pe baza cărora este calculat indicatorul Sharpe.
- Fișierele asociate sunt *sharpe_ratio.c* cu headerul *sharpe_ratio.h* și *liste_simplu_inlantuite.c* cu headerul *liste_simplu_inlantuite.h* din folderul *src*

### 2. *Arbitraj*
- Identifică și valorifică oportunități de arbitraj prin compararea cronologică a prețurilor aceleiași acțiuni pe piețe diferite (ex: Londra, Berlin și Paris).
- Folosește câte o stivă pentru a stoca prețurile de pe fiecare piață în parte și o coadă pentru a stoca oportunitățile de arbitraj descoperite.
- Fișierele asociate sunt *arbitraj.c* cu headerul *arbitraj.h*, *stive.c* cu headerul *stive.h* și *cozi.c* cu headerul *cozi.h* din folderul *src*

### 3. *Diversificarea Portofoliului*
- Transformă acțiuni riscante într-un portofoliu sigur prin găsirea acțiunilor complementare. 
- Modelarea evoluției zilnice a acțiunilor se face folosind arbori binari, iar identificarea acțiunilor ”în oglindă” se realizează prin identificare complementului binar al parcurgerii arborelui privită ca un număr în baza 2 (se coboară prin stănga - se memorează 0; prin dreapta - 1)
- Fișierele asociate sunt *diversificarea_portofoliului.c* cu headerul *diversificarea_portofoliului.h* și *arbori.c* cu headerul *arbori.h* din folderul *src*

### 4. *Lanțuri Markov*
- Se dorește determinarea probabilității ca un preț țintă să fie atins după trecerea unui anumit număr de zile, scrisă sub formă de fracție ireductibilă. Se folosesc stări (intervale fixe în care sunt cuprinse prețurile) și tranziții între stări (trecerea de la o zi la alta). 
- Se utilizează un graf orientat, a cărui matrice de adiacență este adaptată în matricea de tranziție. Important de precizat că probabilitatea de a ne afla într-o stare în ziua curentă depinde doar de probabilitățile din ziua anterioară, nu si de probabilitățile de acum 2, 3, 4, etc zile.
- Fișierele asociate sunt *lanturi_markov.c* cu headerul *lanturi_markov.h* și *fractii.c* cu headerul *fractii.h* din folderul *src*

## Compilare și rulare
Proiectul include un Makefile preconfigurat care gestionează automat compilarea. Fișierul Makefile va prelua automat sursele *.c* din directorul *./src* și va plasa fișierele obiect *.o* în directorul *./bin*. Va denumi executabilul *test*.
### 1. Compilarea
Rulați următoarea comandă în rădăcina proiectului:
    
```
make 
```
### 2. Rulare

Programul așteaptă exact două argumente din linia de comandă: fișierul de intrare și cel de ieșire.

```
./test intrare.in iesire.out
```
### 3. Curățenie

Pentru a șterge executabilul și fișierele obiect generate anterior, rulați:

```
make clean
```
## Posibile îmbunătățiri
- conectarea la API-ul Yahoo Finance pentru a obține mai multe date pentru teste
- adaptarea programului principal (*main.c*) astfel încât să poată fi citite datele dintr-un număr necunoscut de fișiere de intrare și cu format variabil (nu același format standard pentru fiecare fișier)

