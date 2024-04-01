# IPK24CHAT_client
- Autor: Radek Janečka
- email: xjanec34@stud.fit.vutbr.cz
- datum: 27. 3. 2024

##  Obsah
- [1. Teorie](#1-teorie)
  - [1.1. UDP](#11-udp)
  - [1.2. TCP](#12-tcp)
- [2. Návrh](#2-návrh)
- [3. Implementace](#3-implementace)
- [4. Testování](#4-testování)
- [Literatura](#literatura)

## 1. Teorie
Protokol ipk24chat definuje varinty protokolu nad UDP a TCP protokolem transportní vrstvy.
V TCP variantě jsou zprávy posílány textově a UDP varianta zasílá pakety v binární podobě.
### 1.1. UDP
Udp nezaručuje spolehlivý přenos dat, nekontroluje duplikace paketů, může docházet ke ztrátě paketů, k jejich spřeházení pořadí. Obstarání spolehlivosti doručení ,
kontroly duplicitních paketů a spřeházených paketů si musí aplikace zajistit sama.
### 1.2. TCP
TCP zaručuje spolehlivý přenos mezi dvěmi účastníky komunikace. Je nutné inicializovat spojení 3 way handshakem. TCP zaručuje
doručení zpráv ve správném pořadí. Využívá potvrzovacích zpráv k potvrzení, že daná zpráva dorazila. Data jsou přenášena jako kontinuální
tok bytů.
## 2. Návrh
Je využito objektového tak i funkcionálního návrhu. Třída _Packet_ zajišťuje základní rozhraní pro odvozené třídy. Třída _TCP_Packet_ 
dědí od třídy Packet a implementuje metody z abstraktní třídy a implementuje další metody pro správnou reprezentaci TCP varianty paketů 
ipk24chat. Dále existuje třída _UDP_Packet_, která dědí od třídy _Packet_. Tato třída rozšiřuje rozhraní pro UDP variantu protokolu ipk24chat
a dále od ní dědí třídy, které reprezentují jednotlivé typy zpráv protokolu ipk24chat.  

Třída Session propojuje dvě třídy TCP_Session a UDP_Session, které slouží pro řízení jednotlivých variant protokolu ipk24chat. Třída Session
implementuje společné vlastnosti obou variant, co si musí udžet za informace klientská aplikace.  

Poslední skupina tříd, které nemají žádnou společnou obecnějsí třídu, od které by dědily společné vlastnosti. Obecně tyto třídy zapouzdřují
odesílání a příjímání paketů pro jednotlivé varianty transportních protokolů. Pro UDP variantu jsou zde navíc implementovány mechanismy pro 
znovuzaslání paketů a počítání počtu pokusů o zaslaní.

## 3. Implementace
Pro asynchronní chování klienta bylo využito volání poll z hlavičkového souboru poll.h. Pomocí kterého je sledován standartní vstup a příchozí pakety,
který je vytvořen před zahájením spojení. V implementaci je zajištěna kompatibilita se vstupem od uživatele, tak i přesměrování
souboru na stdin a dokonce i přesměrování textového souboru pomocí roury.  

Zatím není ošetřen případ kdy by se mohlo stát, že send metoda odešle méně dat než bylo původně zamíšleno a tím může dojít nakonec ke ztrátě dat.
## 4. Testování
### UDP - Běžná komunikace
#### Vstup klienta:
```text
/auth xjanec34 valid-secret-with-some-randomness Temeraire
/join trubadur
zprava pro test
/rename Marigold
/join bard
Na svou loutnu hral.
```
#### Očekávaný i Skutečný výstup:
```text
$ ./ipk24chat-client -t udp -s anton5.fit.vutbr.cz <test/no_error.txt
Success: Authentication successful.
Server: Temeraire joined trubadur.
Success: Channel trubadur successfully joined.
Server: Marigold joined bard.
Success: Channel bard successfully joined.  
```

### UDP - První příkaz AUTH nemá validní secret
#### Vstup klienta:
```text
/auth notvalid invalid_secret Temeraire
/auth xjanec34 valid-secret-with-some-randomness Temeraire
/join trubadur
zprava pro test
/rename Marigold
/join bard
Na svou loutnu hral.
```
#### Očekávaný i Skutečný výstup:
```text
$ ./ipk24chat-client -t udp -s anton5.fit.vutbr.cz <test/invalid_secret.txt
ERR: Type '/help' for supported Commands.
Success: Authentication successful.
Server: Temeraire joined trubadur.
Success: Channel trubadur successfully joined.
Server: Marigold joined bard.
Success: Channel bard successfully joined.  
```

### UDP - První příkaz AUTH má validní, ale špatný secret
#### Vstup klienta:
```text
/auth notvalid invalid0secret Temeraire
/auth xjanec34 valid-secret-with-some-randomness Temeraire
/join trubadur
zprava pro test
/rename Marigold
/join bard
Na svou loutnu hral.
```
#### Očekávaný i Skutečný výstup:
```text
$ ./ipk24chat-client -t udp -s anton5.fit.vutbr.cz <test/bad_secret.txt
Failure: Authentication failed - Provided user secret is not valid.
Success: Authentication successful.
Server: Temeraire joined discord.general.
Server: Temeraire joined trubadur.
Success: Channel trubadur successfully joined.
Server: Marigold joined bard.
Success: Channel bard successfully joined.  
```

### TCP - Běžná komunikace
#### Vstup klienta:
```text
/auth xjanec34 valid-secret-with-some-randomness Temeraire
/join trubadur
zprava pro test
/rename Marigold
/join bard
Na svou loutnu hral.
```
#### Očekávaný i Skutečný výstup:
```text
$ ./ipk24chat-client -t tcp -s anton5.fit.vutbr.cz <test/no_error.txt
Success: Authentication successful.
Server: Temeraire joined discord.general.
Server: Temeraire joined trubadur.
Success: Channel trubadur successfully joined.
Server: Marigold joined bard.
Success: Channel bard successfully joined.
```

### TCP - První příkaz AUTH nemá validní secret
#### Vstup klienta:
```text
/auth notvalid invalid_secret Temeraire
/auth xjanec34 valid-secret-with-some-randomness Temeraire
/join trubadur
zprava pro test
/rename Marigold
/join bard
Na svou loutnu hral.
```
#### Očekávaný i Skutečný výstup:
```
$ ./ipk24chat-client -t tcp -s anton5.fit.vutbr.cz <test/invalid_secret.txt
ERR: Type '/help' for supported Commands.
Success: Authentication successful.
Server: Temeraire joined discord.general.
Success: Channel trubadur successfully joined.
Server: Temeraire joined trubadur.
Server: Marigold joined bard.
Success: Channel bard successfully joined.
```
## Literatura
