## Machine de mesure

Collez ici le bloc produit par `./machine-info.sh`, puis complétez le contexte de mesure.

## Question 1

```text
$ ./build-release/countword WarAndPeace.txt freqstd
289 ms (sur mac a changer pour ppti)
$ ./build-release/countword WarAndPeace.txt partiton
263 ms (sur mac a changer pour ppti)
$ ./check.sh freqstd.freq partition.freq
All files are identical
Trace à compléter.
```

## Question 2

```text

Trace à compléter.
```
total_words et la table de hachage sont en data race il faut faire une copie de i et non par référence (trivial) join attend bien que tous les thread se finisse pour finir le programme.
## Question 3

```text
Trace à compléter.
```
il résout la data race sur total_words mais pas celle de la table de hachage.

## Question 4

```text
$ ./build-release/countword WarAndPeace.txt mt_mutex 
Preparing to parse WarAndPeace.txt (mode=mt_mutex N=4), containing 3235342 bytes
Total runtime (wall clock) : 152 ms
Trace à compléter.
```
sans atomic on doit mettre l'incrementation de total_word dans la SC.

## Question 5

```text
Trace à compléter.
```

## Question 6

```text
Trace à compléter.
```

## Question 7

```text
Trace à compléter.
```

## Question 8

```text
Trace à compléter.
```

## Question 9

```text
Trace à compléter.
```

## Question 10

```text
Trace à compléter.
```

## Question 11

```text
Trace à compléter.
```
