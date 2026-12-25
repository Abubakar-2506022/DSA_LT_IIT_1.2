# CSE 1215: Exam Prep

Based on your study guide. **Study order:** ① **Complexity, Quicksort, Merge sort** → ② Recursion, Linked list, Sorting theory, Hashing → ③ Binary search, Counting, Radix.

## What gets asked

| Priority | Topic | Seen in old papers as |
|---|---|---|
| 1 | Asymptotic notation | Big-O of nested loops (BSSE 2024, 2025), why worst case |
| 1 | Quicksort | Partition trace, pivot choice, comparison with merge sort, stability |
| 1 | Merge sort and inversions | Full trace, count inversions, stability |
| 2 | Recursion | Solve T(n) = T(n−1) + n, identify a recursive sort |
| 2 | Linked list | Insert into a doubly linked list, pick the best structure |
| 2 | Sorting theory | Lower bound, decision tree for 3 numbers |
| 2 | Hashing | Linear probing table |
| 3 | Binary search, counting and radix sort | Where binary search works, radix stability |

Stacks, queues, trees and heaps are asked in old papers but are not in the syllabus list, so they are skipped.

## Merge sort trace

```text
[38 27 43 3 9 82 10]
[38 27 43 3]           [9 82 10]
[38 27] [43 3]         [9 82] [10]
[38][27] [43][3]       [9][82] [10]
[27 38] [3 43]         [9 82] [10]
[3 27 38 43]           [9 10 82]
[3 9 10 27 38 43 82]
```

An inversion is a pair i < j with a[i] > a[j]. Total = left count + right count + merge count.

## Doubly linked list: insert after current (asked before)

```cpp
node *n = new node{8, "xyz", "01672441139", nullptr, nullptr};
n->next = current->next;
n->previous = current;
if (current->next != nullptr) current->next->previous = n;
current->next = n;
```

## Running the code and checking

- Add `#include <stdlib.h>`, define `swap`, and write your own `main`.
- The step-by-step animations work only in the HTML page.
- Questions 1, 6 and 7 rely on original code that is not in the study guide, so they were not checked against it.
- Confirm the phone number in the doubly linked list question against your paper.

## 1. Main logic at a glance

### Asymptotic notation (BSSE 2024, 2025)

O = **UPPER bound**, Ω = **LOWER bound**, Θ = **TIGHT bound**. Best and worst are kinds of *input*; O, Ω and Θ are kinds of *bound*. We analyse the worst case because it guarantees a limit for every input.

`i+=c` runs about n/c times; `i*=2` runs about log n times. Multiply independent nested loops and add consecutive loops. **If the inner limit depends on the outer variable, SUM it.**

| Notation | Definition for all n ≥ n0 (positive constants) |
|----------|------------------------------------------------|
| O        | 0 ≤ f(n) ≤ c·g(n)                              |
| Ω        | 0 ≤ c·g(n) ≤ f(n)                              |
| Θ        | c1·g(n) ≤ f(n) ≤ c2·g(n)                       |

Growth: 1 \< log n \< √n \< n \< n log n \< n² \< n³ \< 2ⁿ \< n!

Example: 1+2+4+…+n ≈ 2n, so it is O(n), **not n log n**.

### Recursion

A **base case** plus a call on a smaller input.  
T(n/2)+1 = Θ(log n) · T(n−1)+1 = Θ(n) · T(n−1)+n = Θ(n²) · 2T(n/2)+n = Θ(n log n) · 2T(n−1)+1 = Θ(2ⁿ)

**Telescopic method:** write T(n), T(n−1), …, T(2), add the lines and cancel equal terms.

**Halving:** divide by n: T(n)/n = T(n/2)/(n/2) + 1. There are log₂n lines, so T(n) = n·T(1) + n log₂n.

**Recursion tree** for 2T(n/2)+n:

            n            level sum = n
        n/2     n/2      level sum = n
      n/4 n/4 n/4 n/4    level sum = n
      total = n(log2 n + 1) = Θ(n log n)

### Searching

Binary search checks the middle and discards half. It needs **SORTED data AND O(1) access to the middle**, so it gains nothing on a linked list.

    int binarySearch(int a[], int n, int x){
      int lo=0, hi=n-1;
      while(lo<=hi){
        int mid = lo+(hi-lo)/2;   // prevents overflow
        if(a[mid]==x) return mid;
        if(a[mid]

Linear

Binary

Sorted data needed

No

Yes

Best / worst

O(1) / O(n)

O(1) / O(log n)

Extra space

O(1)

O(1) loop, O(log n) recursive

    int linearSearch(int a[], int n, int x){
      for(int i=0;i<n;i++) if(a[i]==x) return i;
      return -1;
    }

### Sorting table

Selection: n², unstable · Bubble (with swap flag) and Insertion: best n, worst n², stable · Merge: n log n, space n, stable · Quick: average n log n, **worst n²**, unstable · Counting: n+k · Radix: d(n+b) · Bucket: average n+k, worst n².

**Selection:** swap the smallest to the front; unstable (2a, 2b, 1). **Bubble:** swap adjacent pairs; stop when a pass makes no swap.

**Quicksort, slide version** (first element as pivot). **The Java code in slide file 34-quicksort fails on \[1, 2\]**; use this:

    int partition(int a[], int left, int right){
      int p=a[left], l=left+1, r=right;
      while(1){
        while(l<=r && a[l]<p) l++;
        while(l<=r && a[r]>=p) r--;
        if(l>r) break;
        swap(&a[l],&a[r]);
      }
      swap(&a[left],&a[r]); return r;
    }

A first or last pivot gives O(n²) on sorted input. A random pivot or median of three is safer.

### Counting, Radix, Bucket

They do not rely only on comparisons, so they can beat n log n. **Counting:** count each value, take running totals, place items from **RIGHT to LEFT** (stable). **Radix:** stable sort by units, tens, then hundreds. **Bucket:** spread into ranges, sort each, join.

170,45,75,90,802,24,2,66 → 170,90,802,2,24,45,75,66 → 802,2,24,45,66,170,75,90 → 2,24,45,66,75,90,170,802

### Linked list

Array access is O(1). A list inserts or deletes at the front in O(1), but access is O(n). **Set the NEW node’s pointers FIRST**, then change the old links.

    // singly: insert after p
    n->next = p->next;  p->next = n;
    // doubly: insert after current
    n->next = current->next;  n->previous = current;
    if(current->next) current->next->previous = n;
    current->next = n;
    // reverse
    while(head){ next=head->next; head->next=prev; prev=head; head=next; }
    return prev;

| Operation               | Array                 | Linked list |
|-------------------------|-----------------------|-------------|
| Access i-th item        | O(1)                  | O(n)        |
| Insert/delete at front  | O(n)                  | O(1)        |
| Insert after known node | O(n)                  | O(1)        |
| Search                  | O(n), sorted O(log n) | O(n)        |

Singly: next only. Doubly: prev and next. Circular: last points to first.

    struct Node { int data; struct Node *next; };
    void insertFront(struct Node **head, int x){
      struct Node *n = malloc(sizeof *n);
      n->data=x; n->next=*head; *head=n;
    }
    void insertEnd(struct Node **head, int x){
      while(*head) head=&(*head)->next;
      insertFront(head,x);
    }
    void deleteValue(struct Node **head, int x){
      while(*head && (*head)->data!=x) head=&(*head)->next;
      if(*head){ struct Node *t=*head; *head=t->next; free(t); }
    }

### Hashing

key → h(key) → slot. Handle collisions with chaining, linear probing, quadratic probing or double hashing. Load factor **α = n/m**. Average O(1), worst O(n). Open addressing needs a marker for deleted slots.

Hash function

Rule

Division

k mod m (m prime, not near a power of 2)

Multiplication

floor(m × frac(k × A)), 0

Mid-square

middle digits of k²

Folding

split the key and add the parts

Universal

random function from a family

| Collision method | Next slot              | Note                 |
|------------------|------------------------|----------------------|
| Chaining         | same slot, linked list | α can exceed 1       |
| Linear           | (h+i) mod m            | primary clustering   |
| Quadratic        | (h+c1·i+c2·i²) mod m   | secondary clustering |
| Double           | (h1+i·h2) mod m        | least clustering     |

A hash set stores keys; a hash map stores key-value pairs. Resize and rehash when α gets high.

## 2. Sorting code

### Code for these sorts

    void swap(int*x,int*y){int t=*x;*x=*y;*y=t;}
    int partition(int a[],int lo,int hi){      // Lomuto
      int p=a[hi], i=lo-1;                     // i: end of the smaller values
      for(int j=lo;j=r) return 0;
      int m=(l+r)/2, i=l, j=m+1, k=l;
      long c=mergeSort(a,t,l,m)+mergeSort(a,t,m+1,r);
      while(i<=m&&j<=r){
        if(a[i]<=a[j]) t[k++]=a[i++];          // left wins ties: stable
        else { c+=m-i+1; t[k++]=a[j++]; }
      }
      while(i<=m) t[k++]=a[i++];
      while(j<=r) t[k++]=a[j++];
      for(k=l;k<=r;k++) a[k]=t[k];
      return c;
    }

## 3. Previous questions (try each one first)

### 1. Loop complexity (2024, 2025)

```text
(i) log n × log n × n/2 → O(n log² n).
(ii) Bounds are 1,2,4…n and each run costs n/2+log n. The bounds add to about 2n → O(n²).
WHY: independent loops multiply. When the inner limit depends on the outer variable, add the costs.
```

### 2. Quicksort vs Merge sort (2024, 2025)

```text
Both average Θ(n log n). WORST: merge n log n, quick n². Merge is stable but needs n extra space. Quick is in place and cache friendly, so it is usually FASTER in practice.
STABILITY: merge takes the left item on ties; quicksort swaps far-apart items.
```

### 3. Inversions in {1,5,6,4,2,3} (2025)

```text
ANSWER: 8. Left {1,5,6}: 0. Right {4,2,3}: 2. While merging, taking 2, 3 and 4 each leaves 2 items in the left half: 6. Total 0+2+6=8.
PAIRS: (5,4) (5,2) (5,3) (6,4) (6,2) (6,3) (4,2) (4,3).
```

### 4. Partition 34,8,64,51,32,13,21,20,40,30 with pivot 32 (2025)

```text
Slide method (swap 32 to the FRONT): 13,8,30,20,21,32,34,51,40,64.
Lomuto (swap 32 to the END): 8,30,13,21,20,32,51,34,40,64.
Both are valid.
TRACE (slide method):
start 32,8,64,51,34,13,21,20,40,30
swap 64,30 → 32,8,30,51,34,13,21,20,40,64
swap 51,20 → 32,8,30,20,34,13,21,51,40,64
swap 34,21 → 32,8,30,20,21,13,34,51,40,64
place pivot: swap 32,13.
```

### 5. T(n)=T(n−1)+n (2025)

```text
Add all the lines: T(1)+2+3+…+n = Θ(n²).
T(n)=T(n−1)+n
T(n−1)=T(n−2)+(n−1)
…
T(2)=T(1)+2
```

### 6. choose(myData,0,10,7) (2025)

```text
RETURNS: vet. Partition indexes in order: 3, 9, 6, 8, 7. The second loop must use right-- (the printed right++ is wrong). high is excluded.
TRACE (low,high → pivot → returns):
0,10 hog → 3
3,10 zoo → 9
3,9 pig → 6
6,9 yak → 8
6,8 vet → 7
The last call (7,8) returns vet.
```

### 7. Recursive sort using maxIndex

```text
SELECTION SORT: move the maximum to the end, then recurse on the rest. O(n²).
Recurrence: T(n)=T(n−1)+n.
```

### 8. Which sorts are stable?

```text
STABLE: insertion, merge, radix (with a stable digit sort). NOT stable: quick, selection.
```

### 9. Lower bound of comparison sorting (2024)

```text
A decision tree needs n! leaves. 2^h ≥ n!, so h ≥ log₂(n!) = Ω(n log n).
Your slide writes O here; Ω is the correct symbol.
```

### 10. Decision tree for a, b, c

```text
a<=b?
 yes: b<=c? yes: abc | no: a<=c? acb : cab
 no:  a<=c? yes: bac | no: b<=c? bca : cba
```

### 11. Hash 2341,4234,2839,430,22,397,3920 into size 7

```text
h = x mod 7: 3, 6, 4, 3→5, 1, 5→0, 0→2.
Index 0 to 6: 397, 22, 3920, 2341, 2839, 430, 4234.
Collisions: 430 (3,4 full → 5), 397 (5,6 full → 0), 3920 (0,1 full → 2).
```

### 12. Choosing a data structure

```text
First come, first served: QUEUE. Random access: ARRAY. Undo: STACK. Unknown size with deletions: LINKED LIST.
```



## Where to read more

| Topic                        | Slide file                            | CLRS 3rd ed.     |
|------------------------------|---------------------------------------|------------------|
| Asymptotic                   | \-                                    | Ch. 3            |
| Recursion                    | Lecture-2.2                           | Ch. 4            |
| Searching                    | Lecture-2 BinarySearch, 3_Linked List | Ex. 2.3-5        |
| Selection, bubble, insertion | Lecture-2.1, InsertionSort            | Ch. 2            |
| Merge, inversions            | Lecture-2.2                           | Ch. 2, Prob. 2-4 |
| Quicksort                    | Lecture-3, Lecture2.3, 34-quicksort   | Ch. 7            |
| Counting, radix, bucket      | Lecture-2.4, L6                       | Ch. 8            |
| Linked list                  | 3\_ and 3.1_Linked List               | Sec. 10.2        |
| Hashing                      | \-                                    | Ch. 11           |

## 4. Last-minute check

**NAME your partition method** · write **Ω, not O**, for the sorting lower bound · do not mix up best case with O · check the pointer order · wrap around with mod m when probing.

Animation practice: [W3Schools DSA](https://www.w3schools.com/dsa/)
