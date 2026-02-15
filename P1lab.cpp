#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <iostream>

using namespace std;

/* =========================
   SUM ARRAY (c[i] = a[i] + b[i])
========================= */

typedef struct {
    long *a;
    long *b;
    long *c;
    int start;
    int end;
} SumArrayArgs;

void* sumArrayWorker(void *arg)
{
    SumArrayArgs *data = (SumArrayArgs*)arg;

    for(int i = data->start; i < data->end; i++)
        data->c[i] = data->a[i] + data->b[i];

    return NULL;
}

void parallel_sum_array(int num_threads, long *a, long *b, long *c, ssize_t size)
{
    pthread_t threads[num_threads];
    SumArrayArgs args[num_threads];

    int chunk = size / num_threads;

    for(int i = 0; i < num_threads; i++)
    {
        args[i].a = a;
        args[i].b = b;
        args[i].c = c;

        args[i].start = i * chunk;

        if(i == num_threads - 1)
            args[i].end = size;
        else
            args[i].end = (i + 1) * chunk;

        pthread_create(&threads[i], NULL, sumArrayWorker, &args[i]);
    }

    for(int i = 0; i < num_threads; i++)
        pthread_join(threads[i], NULL);
}


/* =========================
   PARALLEL SUM
========================= */

typedef struct {
    long *ary;
    int start;
    int end;
    long result;
} SumArgs;

void* sumWorker(void *arg)
{
    SumArgs *data = (SumArgs*)arg;

    long s = 0;
    for(int i = data->start; i < data->end; i++)
        s += data->ary[i];

    data->result = s;
    return NULL;
}

long parallel_sum(int num_threads, long *ary, ssize_t array_size)
{
    pthread_t threads[num_threads];
    SumArgs args[num_threads];

    int chunk = array_size / num_threads;

    for(int i = 0; i < num_threads; i++)
    {
        args[i].ary = ary;
        args[i].start = i * chunk;

        if(i == num_threads - 1)
            args[i].end = array_size;
        else
            args[i].end = (i + 1) * chunk;

        pthread_create(&threads[i], NULL, sumWorker, &args[i]);
    }

    long total = 0;

    for(int i = 0; i < num_threads; i++)
    {
        pthread_join(threads[i], NULL);
        total += args[i].result;
    }

    return total;
}


/* =========================
   PARALLEL SORT
========================= */

typedef struct {
    long *ary;
    int start;
    int end;
} SortArgs;

int compareLong(const void *a, const void *b)
{
    long x = *(long*)a;
    long y = *(long*)b;

    if(x < y) return -1;
    if(x > y) return 1;
    return 0;
}

void* sortWorker(void *arg)
{
    SortArgs *data = (SortArgs*)arg;

    qsort(data->ary + data->start,
          data->end - data->start,
          sizeof(long),
          compareLong);

    return NULL;
}

void merge(long *arr, int left, int mid, int right)
{
    int size = right - left;
    long *temp = (long*)malloc(sizeof(long) * size);

    int i = left;
    int j = mid;
    int k = 0;

    while(i < mid && j < right)
    {
        if(arr[i] <= arr[j])
            temp[k++] = arr[i++];
        else
            temp[k++] = arr[j++];
    }

    while(i < mid) temp[k++] = arr[i++];
    while(j < right) temp[k++] = arr[j++];

    for(int x = 0; x < size; x++)
        arr[left + x] = temp[x];

    free(temp);
}

long parallel_sort(int num_threads, long *ary, ssize_t array_size)
{
    pthread_t threads[num_threads];
    SortArgs args[num_threads];

    int chunk = array_size / num_threads;

    for(int i = 0; i < num_threads; i++)
    {
        args[i].ary = ary;
        args[i].start = i * chunk;

        if(i == num_threads - 1)
            args[i].end = array_size;
        else
            args[i].end = (i + 1) * chunk;

        pthread_create(&threads[i], NULL, sortWorker, &args[i]);
    }

    for(int i = 0; i < num_threads; i++)
        pthread_join(threads[i], NULL);

    int current = chunk;

    while(current < array_size)
    {
        for(int left = 0; left < array_size; left += 2 * current)
        {
            int mid = left + current;
            int right = left + 2 * current;

            if(mid < array_size)
            {
                if(right > array_size) right = array_size;
                merge(ary, left, mid, right);
            }
        }
        current *= 2;
    }

    return 0;
}


/* =========================
   MAIN (INPUT + OUTPUT)
========================= */

int main()
{
    int n, threads;

    printf("Enter array size: ");
    scanf("%d", &n);

    printf("Enter number of threads: ");
    scanf("%d", &threads);

    long a[n], b[n], c[n];

    printf("Enter elements of array A:\n");
    for(int i=0;i<n;i++) scanf("%ld",&a[i]);

    printf("Enter elements of array B:\n");
    for(int i=0;i<n;i++) scanf("%ld",&b[i]);

    parallel_sum_array(threads, a, b, c, n);

    printf("\nSum Array Result:\n");
    for(int i=0;i<n;i++) printf("%ld ", c[i]);

    long total = parallel_sum(threads, c, n);
    printf("\nTotal Sum = %ld\n", total);

    parallel_sort(threads, c, n);

    printf("\nSorted Array:\n");
    for(int i=0;i<n;i++) printf("%ld ", c[i]);

    printf("\n");

    printf("\nPress Enter to exit...");
    getchar();

    return 0;
}