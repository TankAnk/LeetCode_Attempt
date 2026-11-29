void swap(int *a, int *b)
{
  int tmp = *a;
  *a = *b;
  *b = tmp;
}

/*=============== MEAN HEAP ===============*/
#define MAX_SIZE 9899902

typedef struct MinHeap
{
  unsigned int *vals;
  unsigned int capacity;
  unsigned int size;
} MinHeap;

MinHeap *create_min_heap(unsigned int capacity)
{
  MinHeap *heap = malloc(sizeof(*heap));
  heap->vals = malloc(capacity * sizeof(*heap->vals));
  heap->capacity = capacity;
  heap->size = 0;

  return heap;
}

int get_parent(int idx)
{
  if (idx == 0)
    return -1;

  return (idx - 1) / 2;
}

int get_left_child(int idx)
{
  return (idx * 2 + 1);
}

bool push_min_heap(MinHeap *heap, unsigned int val)
{
  if (!heap || heap->size == heap->capacity)
    return false;

  // Insert the value at the end and increase the size.
  heap->vals[(heap->size)++] = val;

  /*
    - Move the last node to the correct position.
    - Keep moving the current node up by swapping it with its parent if:
    + It has a parent AND
    + Its value is smaller than the parent's value.
  */
  int current = heap->size - 1;
  int parent = get_parent(heap->size - 1);
  while (parent >= 0 && heap->vals[current] < heap->vals[parent])
  {
    swap(&heap->vals[current], &heap->vals[parent]);
    current = parent;
    parent = get_parent(current);
  }

  return true;
}

bool pop_min_heap(MinHeap *heap, unsigned int *val)
{
  if (!heap || heap->size == 0)
    return false;

  *val = heap->vals[0];
  // Swap the first and last element.
  swap(&heap->vals[0], &heap->vals[heap->size - 1]);
  // Decrese the size by 1.
  (heap->size)--;

  /*
    - Move the root element to the correct position.
    - Keep pushing the current element down by switching it with its smallest child that is smaller than its value.
  */
  int current = 0;

  while (1)
  {
    int left = get_left_child(current);
    int right = left + 1;
    int smallest = current;

    if (left < heap->size && heap->vals[left] < heap->vals[smallest])
      smallest = left;

    if (right < heap->size && heap->vals[right] < heap->vals[smallest])
      smallest = right;

    if (smallest != current)
    {
      swap(&heap->vals[current], &heap->vals[smallest]);
      current = smallest;
    }
    else
      break;
  }

  return true;
}

void free_heap(MinHeap *heap)
{
  if (!heap)
    return;

  free(heap->vals);
  free(heap);
}

int nthSuperUglyNumber(int n, int *primes, int primesSize)
{
  unsigned int result = 1;
  MinHeap *heap = create_min_heap(MAX_SIZE);
  push_min_heap(heap, 1);

  while (n > 0)
  {
    pop_min_heap(heap, &result);

    while (heap->size != 0 && heap->vals[0] == result)
      pop_min_heap(heap, &result);

    for (int i = 0; i < primesSize; i++)
    {
      if (primes[i] <= INT_MAX / result)
        push_min_heap(heap, primes[i] * result);

      if (result % primes[i] == 0)
        break;
    }

    n--;
  }

  return (int)result;
}
