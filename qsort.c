
#include "my_qsort.h"
#include <stdlib.h>
#include <time.h>

/*
  quicksort эрэмбэлэх аргын цааш хуваагдах ёсгүй хэмжээ
*/
#ifndef CUTOFF
#define CUTOFF 10
#endif

static int init_seed = 0;

/*
  Оруулан эрэмбэлэх функц.
  [lo, hi] завсрын тоонуудыг эрэмбэлнэ.
*/
static void insertion_sort(int a[], int lo, int hi)
{
    int i, j, key;

    for (i = lo + 1; i <= hi; i++) {
        key = a[i];
        j = i - 1;

        while (j >= lo && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }

        a[j + 1] = key;
    }
}

/*
  Хоёр утгыг хооронд солих функц
*/
static void swap(int *a, int *b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

/*
  [lo, hi] завсрыг санамсаргүйгээр холих функц.
*/
static void random_shuffle(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (init_seed == 0) {
        srand(time(NULL));
        init_seed = 1;
    }

    int i, j;

    for (i = hi; i > lo; i--) {
        j = lo + rand() % (i - lo + 1);
        swap(&a[i], &a[j]);
    }
}

/*
  1-pivot хурдан эрэмбэлэх функц.
*/
static void _single_pivot_qsort(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (hi - lo + 1 <= CUTOFF) {
        insertion_sort(a, lo, hi);
        return;
    }

    int pivot = a[lo];
    int i = lo + 1;
    int j = hi;

    while (1) {
        while (i <= hi && a[i] < pivot)
            i++;

        while (j > lo && a[j] > pivot)
            j--;

        if (i >= j)
            break;

        swap(&a[i], &a[j]);
        i++;
        j--;
    }

    swap(&a[lo], &a[j]);

    _single_pivot_qsort(a, lo, j - 1);
    _single_pivot_qsort(a, j + 1, hi);
}

/*
  wrapper function for _single_pivot_qsort
*/
void single_pivot_qsort(int a[], int lo, int hi)
{
    random_shuffle(a, lo, hi);
    _single_pivot_qsort(a, lo, hi);
}

/*
  Dual-pivot хурдан эрэмбэлэх функц
*/
static void _dual_pivot_qsort(int a[], int lo, int hi)
{
    if (lo >= hi)
        return;

    if (hi - lo + 1 <= CUTOFF) {
        insertion_sort(a, lo, hi);
        return;
    }

    if (a[lo] > a[hi])
        swap(&a[lo], &a[hi]);

    int pivot1 = a[lo];
    int pivot2 = a[hi];

    int left = lo + 1;
    int right = hi - 1;
    int i = left;

    while (i <= right) {
        if (a[i] < pivot1) {
            swap(&a[i], &a[left]);
            left++;
            i++;
        }
        else if (a[i] > pivot2) {
            while (a[right] > pivot2 && i < right)
                right--;

            swap(&a[i], &a[right]);
            right--;

            if (a[i] < pivot1) {
                swap(&a[i], &a[left]);
                left++;
            }

            i++;
        }
        else {
            i++;
        }
    }

    left--;
    right++;

    swap(&a[lo], &a[left]);
    swap(&a[hi], &a[right]);

    _dual_pivot_qsort(a, lo, left - 1);
    _dual_pivot_qsort(a, left + 1, right - 1);
    _dual_pivot_qsort(a, right + 1, hi);
}

void dual_pivot_qsort(int a[], int lo, int hi)
{
    random_shuffle(a, lo, hi);
    _dual_pivot_qsort(a, lo, hi);
}
