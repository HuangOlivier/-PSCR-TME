## Question 1

```$ ./build/TME4 -m resize -i input_images -o output_reference
Image resizer starting with input folder 'input_images', output folder 'output_reference', mode 'resize', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x20500d300 (main): 2652 ms CPU
Total runtime (wall clock): 2766 ms
Memory usage: Resident: 498 MB, Peak: 498 MB
Peak RSS (bytes): 522321920
Total CPU time across all threads: 2652 ms

```
```$ ./build/TME4 -m pipe -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16b4ab000 (treatImage): 2623 ms CPU
Thread 0x20500d300 (main): 16 ms CPU
Total runtime (wall clock): 2743 ms
Memory usage: Resident: 498 MB, Peak: 498 MB
Peak RSS (bytes): 522305536
Total CPU time across all threads: 2639 ms
```

I/O -> find load save
CPU -> loadd save resize

plus de thread -> gain de performance sur les I/O (globalement tout sauf find qui n'a pas vraiment besoin de plusieur thread)

## Question 2

```12345
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 1
Thread 0x16b30f000 (treatImage): 2634 ms CPU
Thread 0x20500d300 (main): 18 ms CPU
Total runtime (wall clock): 2828 ms
Memory usage: Resident: 492 MB, Peak: 492 MB
Peak RSS (bytes): 515833856
Total CPU time across all threads: 2652 ms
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
Thread 0x16dca3000 (treatImage): 2650 ms CPU
Thread 0x20500d300 (main): 19 ms CPU
Total runtime (wall clock): 2828 ms
Memory usage: Resident: 491 MB, Peak: 491 MB
Peak RSS (bytes): 515080192
Total CPU time across all threads: 2669 ms
```

```$ ./build/TME4 -m pipe_mt -n 4 -i input_images -o output_images
Image resizer starting with input folder 'input_images', output folder 'output_images', mode 'pipe_mt', nthreads 4, nbread 1, nbresize 1, nbwrite 1, queue_size 10
Thread 0x16d76b000 (treatImage): 690 ms CPU
Thread 0x16d6df000 (treatImage): 745 ms CPU
Thread 0x16d653000 (treatImage): 754 ms CPU
Thread 0x16d7f7000 (treatImage): 792 ms CPU
Thread 0x20500d300 (main): 16 ms CPU
Total runtime (wall clock): 949 ms
Memory usage: Resident: 877 MB, Peak: 877 MB
Peak RSS (bytes): 919470080
Total CPU time across all threads: 2997 ms
```
On voit bien que plusieurs threads accelere le total runtime

## Question 4

```text
...
```

## Question 5

```text
...
```

## Question 6

```text
...
```

## Question 7

```text
...
```

## Question 8

```text
...
```

## Question 9

```text
...
```
