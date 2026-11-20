# TME5 : réponses et traces

Un titre par question. Sous chaque titre : la réponse si la question en demande une, et la
commande avec sa ligne `Total time`, collée telle quelle entre triples backquotes.

## Machine de mesure

Cœurs, fréquence, RAM, compilateur, OS, configuration (Release).
```text
Date : 2026-11-20 13:46 UTC
Système : Darwin 27.2.0 arm64
macOS : 27.2.1
CPU : Apple M2
Cœurs physiques : 8
CPU logiques : 8
Fréquence maximale : non exposée par le système
Compilateur par défaut : Apple clang version 15.0.0 (clang-1500.3.9.4)
```

À compléter : Debug/Release, machine native/VM/WSL/conteneur, charge concurrente.
La fréquence réelle varie avec la charge, le turbo et la température.

## Question 1

## Question 2
```$ ./build-release/TME5 -m sequential -W 100 -H 100
Total time 6ms.
```

## Question 3

```$ ./build-release/TME5 -m ThreadPerPixel -W 100 -H 100
Total time 754ms.
```

## Question 4

```$ ./build-release/TME5 -m ThreadPerRow -W 100 -H 100
Total time 6ms.
```

## Question 5

## Question 6

## Question 7

## Question 8

## Question 9

## Question 10

## Question 11 (bonus)
