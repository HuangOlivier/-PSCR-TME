# TME2 : réponses et traces

Un titre par question. Sous chaque titre : la réponse si la question en demande une, et la trace de l'exécution
de votre code, collée telle quelle entre triples backquotes. On peut couper le milieu d'une trace longue, on garde
les dernières lignes, avec le temps d'exécution.

## Machine de mesure

```text
Date : 2026-09-28 09:13 UTC
Système : Linux 6.12.90+deb13.1-amd64 x86_64
Distribution : Debian GNU/Linux 13 (trixie)
CPU logiques (système) : 24
CPU : 13th Gen Intel(R) Core(TM) i7-13700
Threads par cœur : 2
Cœurs par socket : 16
Sockets : 1
Fréquence maximale annoncée (MHz) : 5200.0000
CPU logiques disponibles pour ce processus : 24
RAM visible : 31.0 GiB
Compilateur par défaut : c++ (Debian 14.2.0-19) 14.2.0
```

À compléter : Debug/Release, machine native/VM/WSL/conteneur, charge concurrente.
La fréquence réelle varie avec la charge, le turbo et la température.

## Question 1

```
$ ./build-debug/countword WarAndPeace.txt 
565500: to
Finished parsing.
Found a total of 565527 words.
Total runtime (wall clock) : 746 ms
```

```
$ ./build-release/countword WarAndPeace.txt 
565500: to
Finished parsing.
Found a total of 565527 words.
Total runtime (wall clock) : 81 ms
```

## Question 2

```
$ ./build-debug/countword WarAndPeace.txt 
Parsing WarAndPeace.txt (mode=count)
Finished parsing.
Found a total of 565527 words.
Total runtime (wall clock) : 724 ms
```

```
$./build-release/countword WarAndPeace.txt 
Parsing WarAndPeace.txt (mode=count)
Finished parsing.
Found a total of 565527 words.
Total runtime (wall clock) : 76 ms
```
On peut voir une petite amélioration au niveau du temps d'éxécution.

## Question 3

```
$ ./build-debug/countword WarAndPeace.txt unique
Parsing WarAndPeace.txt (mode=unique)
Found 20332 unique words.
Total runtime (wall clock) : 6931 ms
```

```
$ ./build-release/countword WarAndPeace.txt unique
Parsing WarAndPeace.txt (mode=unique)
Found 20332 unique words.
Total runtime (wall clock) : 1162 ms
```

## Question 4

```
$ ./build-release/countword WarAndPeace.txt freq
Parsing WarAndPeace.txt (mode=freq)
Found 20332 unique words.
war : 298
peace : 114
toto : 0
Total runtime (wall clock) : 1247 ms
```

```
$ ./build-debug/countword WarAndPeace.txt freq
Parsing WarAndPeace.txt (mode=freq)
Found 20332 unique words.
war : 298
peace : 114
toto : 0
Total runtime (wall clock) : 7312 ms
```

## Question 5

```
$ ./build-release/countword WarAndPeace.txt freq
Parsing WarAndPeace.txt (mode=freq)
the : 34562
and : 22148
to : 16709
of : 14990
a : 10513
he : 9809
in : 8800
his : 7965
that : 7806
was : 7327
Total runtime (wall clock) : 1268 ms
```


## Question 6

```
```

```
```

## Question 7

## Question 8

## Question 9

## Question 10 (bonus)
