## Question 1

```$ ./build/TME4 -m resize -i input_images -o output_reference
Image resizer starting with input folder 'input_images', output folder 'output_reference', mode 'resize', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x20500d300 (main): 4576 ms CPU
Total runtime (wall clock): 4817 ms
Memory usage: Resident: 293 MB, Peak: 402 MB
Peak RSS (bytes): 421199872
Total CPU time across all threads: 4576 ms

```
```$ ./build/TME4 -m pipe -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16b7eb000 (treatImage): 4547 ms CPU
Thread 0x20500d300 (main): 27 ms CPU
Total runtime (wall clock): 4807 ms
Memory usage: Resident: 254 MB, Peak: 489 MB
Peak RSS (bytes): 512753664
Total CPU time across all threads: 4574 ms
```

I/O -> find load save
CPU -> loadd save resize

plus de thread -> gain de performance sur les I/O (globalement tout sauf find qui n'a pas vraiment besoin de plusieur thread)

## Question 2

```12345
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
Thread 0x16b3af000 (treatImage): 4552 ms CPU
Thread 0x20500d300 (main): 27 ms CPU
Total runtime (wall clock): 4796 ms
Memory usage: Resident: 365 MB, Peak: 498 MB
Peak RSS (bytes): 522125312
Total CPU time across all threads: 4579 ms
```
```13245 ça se bloque car findimagefile va chercher les image et va push les chemin or comme la file a une capacité de 1 il ne peux push que un chemin a la fois et sans worker il ne peux pas traiter les images.

Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
```
```12435 le programme va juste s'arreter sans avoir rien traité car il a reçu le poison pill
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
Thread 0x16f47f000 (treatImage): 0 ms CPU
```
```12354 le programme va pouvoir traiter les images mais ne s'arretera pas.
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
```

## Question 3

```$ ./build/TME4 -m pipe_mt -n 1 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe_mt', nthreads 1, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16fbbb000 (treatImage): 4534 ms CPU
Thread 0x20500d300 (main): 27 ms CPU
Total runtime (wall clock): 4787 ms
Memory usage: Resident: 182 MB, Peak: 408 MB
Peak RSS (bytes): 427687936
Total CPU time across all threads: 4561 ms
```

```$ ./build/TME4 -m pipe_mt -n 4 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe_mt', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16b3cf000 (treatImage): 1413 ms CPU
Thread 0x16b45b000 (treatImage): 1451 ms CPU
Thread 0x16b4e7000 (treatImage): 1520 ms CPU
Thread 0x16b573000 (treatImage): 1629 ms CPU
Thread 0x20500d300 (main): 28 ms CPU
Total runtime (wall clock): 2158 ms
Memory usage: Resident: 723 MB, Peak: 826 MB
Peak RSS (bytes): 866074624
Total CPU time across all threads: 6041 ms
```
On voit bien que plusieurs threads accelere le total runtime

## Question 4

```text
...
```

## Question 5

```$ ./build-release/TME4 -m mt_pipeline -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'mt_pipeline', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16b1df000 (reader): 4072 ms CPU
Thread 0x16b26b000 (resizer): 3 ms CPU
Thread 0x16b2f7000 (saver): 523 ms CPU
Thread 0x20500d300 (main): 45 ms CPU
Total runtime (wall clock): 4406 ms
Memory usage: Resident: 522 MB, Peak: 698 MB
Peak RSS (bytes): 731480064
Total CPU time across all threads: 4643 ms
```
```$ ./build-release/TME4 -m mt_pipeline -r 4 -s 4 -w 4 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'mt_pipeline', nthreads 4, nbread 4, nbresize 4, nbwrite 4, queue_size 10
Thread 0x16f92f000 (reader): 4078 ms CPU
Thread 0x16f9bb000 (resizer): 3 ms CPU
Thread 0x16fa47000 (saver): 522 ms CPU
Thread 0x20500d300 (main): 40 ms CPU
Total runtime (wall clock): 4252 ms
Memory usage: Resident: 617 MB, Peak: 697 MB
Peak RSS (bytes): 731185152
Total CPU time across all threads: 4643 ms
```
## Question 6

```$ ./build-release/TME4 -m mt_pipeline -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'mt_pipeline', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16d6f3000 (reader): 4087 ms CPU
Thread 0x16d77f000 (resizer): 2 ms CPU
Thread 0x16d80b000 (saver): 525 ms CPU
Thread 0x20500d300 (main): 27 ms CPU
Total runtime (wall clock): 4271 ms
Memory usage: Resident: 596 MB, Peak: 637 MB
Peak RSS (bytes): 668418048
Total CPU time across all threads: 4641 ms
```

```$ ./build-release/TME4 -m mt_pipeline -r 4 -s 4 -w 4 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'mt_pipeline', nthreads 4, nbread 4, nbresize 4, nbwrite 4, queue_size 10
Thread 0x16ff43000 (reader): 1256 ms CPU
Thread 0x1700e7000 (reader): 1284 ms CPU
Thread 0x17005b000 (reader): 1411 ms CPU
Thread 0x16ffcf000 (reader): 1446 ms CPU
Thread 0x17028b000 (resizer): 1 ms CPU
Thread 0x170173000 (resizer): 1 ms CPU
Thread 0x170317000 (resizer): 1 ms CPU
Thread 0x1701ff000 (resizer): 1 ms CPU
Thread 0x170547000 (saver): 243 ms CPU
Thread 0x1704bb000 (saver): 180 ms CPU
Thread 0x17042f000 (saver): 179 ms CPU
Thread 0x1703a3000 (saver): 182 ms CPU
Thread 0x20500d300 (main): 28 ms CPU
Total runtime (wall clock): 2290 ms
Memory usage: Resident: 792 MB, Peak: 866 MB
Peak RSS (bytes): 907722752
Total CPU time across all threads: 6213 ms
```
le pipeline mt et moins efficace que le pipe mt car il perd trop de temps a attendre l'etape d'avant (perte de temps sur le passage a l'etape suivante vu qu'il donne le travail a un autre thread)

## Question 7

```$ ./measure.sh reference
config           elapsed_ms       cpu_ms   peak_rss_bytes    files   exit check
reference              5346         4822        400490496       41      0 REFERENCE
```

```$ ./measure.sh pipe_mt 1 2 4 8
config           elapsed_ms       cpu_ms   peak_rss_bytes    files   exit check
1                      5051         4610        430702592       41      0 OK
2                      2526         4542        686637056       41      0 OK
4                      1614         5309        927252480       41      0 OK
8                      1550         5948       1007714304       41      0 OK
```

```$ ./measure.sh pipeline 1/1/1 2/1/1 1/2/1 1/1/2
config           elapsed_ms       cpu_ms   peak_rss_bytes    files   exit check
1/1/1                  4488         4686        691306496       41      0 OK
2/1/1                  2450         5046        890372096       41      0 OK
1/2/1                  5269         5391        738836480       41      0 OK
1/1/2                  4235         4595        756187136       41      0 OK
```
```avec 8 thread $ ./measure.sh pipeline 1/1/1 2/1/1 1/2/1 3/2/3
config           elapsed_ms       cpu_ms   peak_rss_bytes    files   exit check
1/1/1                  4130         4590        777109504       41      0 OK
2/1/1                  2255         4643        995409920       41      0 OK
1/2/1                  4139         4610        806125568       41      0 OK
3/2/3                  1531         4685       1159299072       41      0 OK
## Question 8

```text
...
```

## Question 9

```text
...
```
