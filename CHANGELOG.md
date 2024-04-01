## Stručné informace implementovaných funkcí
- byla implementována TCP i UDP varianta
- není ošetřen případ při použití send, kdy by mohlo dojít k odeslání méně bytů než klientská aplikace požaduje
- klient zvládne číst příkazy jak od uživatele, tak i z roury, nebo i z přesměrovaného souboru na stdin
- pro asynchronní chování bylo využito systémové volání poll(...)
- byl navíc přídán flag -g pro povolení debug výstupu
- klientská aplikace pokaždé po ukončení spojení při UDP komunikaci čeká tolikrát dle početu znovuzasání a to pokaždé po dobu trvání timeoutu.
- dále si nejsem vědom dalších nedostatků
