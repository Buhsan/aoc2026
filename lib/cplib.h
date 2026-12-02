#pragma once

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// hash helpers
static inline uint64_t hash_u64(uint64_t x) {
  x += 0x9e3779b97f4a7c15ULL;
  x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
  x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
  return x ^ (x >> 31);
}

static inline uint64_t hash_bytes(const void *data, size_t len) {
  const uint8_t *p = (const uint8_t *)data;
  uint64_t h = 14695981039346656037ULL;
  for (size_t i = 0; i < len; i++) {
    h ^= p[i];
    h *= 1099511628211ULL;
  }
  return h;
}

/* Vector
 * - defVector(T, Name): generates a type-safe vector of type T named Name
 * - struct Name:
 *     data : pointer to the dynamic array
 *     size : current number of elements (size_t)
 *     cap  : total allocated capacity (size_t)
 *
 * - void reserve(Name *v, size_t newCap)
 *     Helper function for push_back. Reallocates the array to a new capacity
 *     (newCap) if newCap is larger than the current capacity.
 * - void push_back(Name *v, T val)
 *     Appends val to the end of v, doubling capacity when full.
 * - T pop(Name *v)
 *     Removes and returns the last element of v (assumes non-empty).
 * - T back(const Name *v)
 *     Returns the last element of v without removing it (assumes non-empty).
 * - bool isEmpty(const Name *v)
 *     Returns true if v has no elements, false otherwise.
 * - void clear(Name *v)
 *     Clears v logically by setting size to 0 (keeps allocated memory).
 * - void free(Name *v)
 *     Frees allocated memory and resets data, size, and cap to 0/NULL.
 */

#define defVector(T, Name)                                                     \
  typedef struct {                                                             \
    T *data;                                                                   \
    size_t size;                                                               \
    size_t cap;                                                                \
  } Name;                                                                      \
                                                                               \
  static inline void Name##_reserve(Name *v, size_t newCap) {                  \
    if (newCap <= v->cap)                                                      \
      return;                                                                  \
    T *tmp = (T *)realloc(v->data, newCap * sizeof(T));                        \
    if (!tmp) {                                                                \
      perror("realloc");                                                       \
      exit(1);                                                                 \
    }                                                                          \
    v->data = tmp;                                                             \
    v->cap = newCap;                                                           \
  }                                                                            \
                                                                               \
  static inline void Name##_push_back(Name *v, T val) {                        \
    if (v->size == v->cap) {                                                   \
      Name##_reserve(v, v->cap == 0 ? 8 : v->cap * 2);                         \
    }                                                                          \
    v->data[v->size++] = val;                                                  \
  }                                                                            \
                                                                               \
  static inline T Name##_pop(Name *v) { return v->data[--v->size]; }           \
  static inline T Name##_back(const Name *v) { return v->data[v->size - 1]; }  \
  static inline bool Name##_isEmpty(const Name *v) { return v->size == 0; }    \
  static inline void Name##_clear(Name *v) { v->size = 0; }                    \
  static inline void Name##_free(Name *v) {                                    \
    free(v->data);                                                             \
    v->data = NULL;                                                            \
    v->size = 0;                                                               \
    v->cap = 0;                                                                \
  }

/* Queue
 * - defQueue(T, Name): generates a type-safe FIFO queue of type T named Name
 * - struct Name:
 *     data : pointer to the circular buffer
 *     head : index of the front element to pop next (size_t)
 *     tail : index where the next element will be pushed (size_t)
 *     size : current number of elements in the queue (size_t)
 *     cap  : total allocated slots; always a power of 2
 *
 * - void grow(Name *q, size_t newCap)
 *     Internal helper. Allocates a new buffer of size newCap (must be a power
 *     of 2), unwraps elements in FIFO order starting at index 0, and frees
 *     the old buffer.
 * - void push(Name *q, T val)
 *     Adds val to the back of q, growing the buffer if size == cap.
 * - T pop(Name *q)
 *     Removes and returns the front element of q (assumes non-empty).
 * - T front(const Name *q)
 *     Returns the front element of q without removing it (assumes non-empty).
 * - bool isEmpty(const Name *q)
 *     Returns true if q has no elements, false otherwise.
 * - void clear(Name *q)
 *     Resets size, head, and tail to 0 (keeps allocated memory).
 * - void free(Name *q)
 *     Frees allocated memory and resets all fields to 0/NULL.
 */

#define defQueue(T, Name)                                                      \
  typedef struct {                                                             \
    T *data;                                                                   \
    size_t head;                                                               \
    size_t tail;                                                               \
    size_t size;                                                               \
    size_t cap;                                                                \
  } Name;                                                                      \
                                                                               \
  static inline void Name##_grow(Name *q, size_t newCap) {                     \
    if (newCap <= q->cap)                                                      \
      return;                                                                  \
    T *tmp = (T *)malloc(newCap * sizeof(T));                                  \
    if (!tmp) {                                                                \
      perror("malloc");                                                        \
      exit(1);                                                                 \
    }                                                                          \
    for (size_t i = 0; i < q->size; i++) {                                     \
      tmp[i] = q->data[(q->head + i) & (q->cap - 1)];                          \
    }                                                                          \
    free(q->data);                                                             \
    q->data = tmp;                                                             \
    q->head = 0;                                                               \
    q->tail = q->size;                                                         \
    q->cap = newCap;                                                           \
  }                                                                            \
                                                                               \
  static inline void Name##_push(Name *q, T val) {                             \
    if (q->size == q->cap) {                                                   \
      Name##_grow(q, q->cap == 0 ? 8 : q->cap * 2);                            \
    }                                                                          \
    q->data[q->tail] = val;                                                    \
    q->tail = (q->tail + 1) & (q->cap - 1);                                    \
    q->size++;                                                                 \
  }                                                                            \
                                                                               \
  static inline T Name##_pop(Name *q) {                                        \
    T val = q->data[q->head];                                                  \
    q->head = (q->head + 1) & (q->cap - 1);                                    \
    q->size--;                                                                 \
    return val;                                                                \
  }                                                                            \
                                                                               \
  static inline T Name##_front(const Name *q) { return q->data[q->head]; }     \
  static inline bool Name##_isEmpty(const Name *q) { return q->size == 0; }    \
  static inline void Name##_clear(Name *q) {                                   \
    q->size = q->head = q->tail = 0;                                           \
  }                                                                            \
  static inline void Name##_free(Name *q) {                                    \
    free(q->data);                                                             \
    q->data = NULL;                                                            \
    q->head = q->tail = q->size = q->cap = 0;                                  \
  }

/* Hash Map (Open Addressing with Linear Probing)
 * - defHashMap(K, V, Name, HashFn, EqFn):
 *     K, V   : key and value types
 *     Name   : generated struct/function prefix
 *     HashFn : uint64_t fn(K) returning a hash for a key
 *     EqFn   : bool fn(K, K) returning true if two keys are equal
 * - struct Name_Entry:
 *     key, val : stored key-value pair
 *     state    : 0 = empty, 1 = occupied, 2 = deleted (tombstone)
 * - struct Name:
 *     entries : array of hash table slots (always iterate 0..cap-1, not size)
 *     size    : number of active (occupied) entries
 *     used    : occupied + tombstone slots (controls load factor <= 50%)
 *     cap     : total table slots; always a power of 2 for bitmask indexing
 * - void grow(Name *m, size_t newCap)
 *     Internal helper. Allocates a zeroed table of newCap slots (power of 2),
 *     rehashes all active entries (dropping tombstones), and frees old table.
 * - void put(Name *m, K key, V val)
 *     Inserts key -> val, or overwrites val if key already exists. Grows when
 *     load exceeds 50%.
 * - V *get(const Name *m, K key)
 *     Returns a pointer to the stored value (allows in-place edits like
 * (*v)++), or NULL if key is not found.
 * - bool contains(const Name *m, K key)
 *     Returns true if key exists in m, false otherwise.
 * - bool erase(Name *m, K key)
 *     Marks key's slot as a tombstone (state = 2) and decrements size.
 *     Returns true if found and deleted, false otherwise.
 * - void clear(Name *m)
 *     Zeroes all slots and resets size and used to 0 (keeps allocated memory).
 * - void free(Name *m)
 *     Frees allocated memory and resets all fields to 0/NULL.
 */
#define defHashMap(K, V, Name, HashFn, EqFn)                                   \
  typedef struct {                                                             \
    K key;                                                                     \
    V val;                                                                     \
    uint8_t state;                                                             \
  } Name##_Entry;                                                              \
                                                                               \
  typedef struct {                                                             \
    Name##_Entry *entries;                                                     \
    size_t size;                                                               \
    size_t used;                                                               \
    size_t cap;                                                                \
  } Name;                                                                      \
                                                                               \
  static inline void Name##_grow(Name *m, size_t newCap) {                     \
    Name##_Entry *next = (Name##_Entry *)calloc(newCap, sizeof(Name##_Entry)); \
    if (!next) {                                                               \
      perror("calloc");                                                        \
      exit(1);                                                                 \
    }                                                                          \
    size_t mask = newCap - 1;                                                  \
    for (size_t i = 0; i < m->cap; i++) {                                      \
      if (m->entries[i].state == 1) {                                          \
        size_t idx = (size_t)HashFn(m->entries[i].key) & mask;                 \
        while (next[idx].state == 1) {                                         \
          idx = (idx + 1) & mask;                                              \
        }                                                                      \
        next[idx] = m->entries[i];                                             \
      }                                                                        \
    }                                                                          \
    free(m->entries);                                                          \
    m->entries = next;                                                         \
    m->cap = newCap;                                                           \
    m->used = m->size;                                                         \
  }                                                                            \
                                                                               \
  static inline void Name##_put(Name *m, K key, V val) {                       \
    if (m->cap == 0 || (m->used + 1) * 2 > m->cap) {                           \
      Name##_grow(m, m->cap == 0 ? 16 : m->cap * 2);                           \
    }                                                                          \
    size_t mask = m->cap - 1;                                                  \
    size_t idx = (size_t)HashFn(key) & mask;                                   \
    size_t first_tomb = (size_t)-1;                                            \
    while (m->entries[idx].state != 0) {                                       \
      if (m->entries[idx].state == 1 && EqFn(m->entries[idx].key, key)) {      \
        m->entries[idx].val = val;                                             \
        return;                                                                \
      }                                                                        \
      if (m->entries[idx].state == 2 && first_tomb == (size_t)-1) {            \
        first_tomb = idx;                                                      \
      }                                                                        \
      idx = (idx + 1) & mask;                                                  \
    }                                                                          \
    if (first_tomb != (size_t)-1) {                                            \
      idx = first_tomb;                                                        \
    } else {                                                                   \
      m->used++;                                                               \
    }                                                                          \
    m->entries[idx].key = key;                                                 \
    m->entries[idx].val = val;                                                 \
    m->entries[idx].state = 1;                                                 \
    m->size++;                                                                 \
  }                                                                            \
                                                                               \
  static inline V *Name##_get(const Name *m, K key) {                          \
    if (m->cap == 0)                                                           \
      return NULL;                                                             \
    size_t mask = m->cap - 1;                                                  \
    size_t idx = (size_t)HashFn(key) & mask;                                   \
    while (m->entries[idx].state != 0) {                                       \
      if (m->entries[idx].state == 1 && EqFn(m->entries[idx].key, key)) {      \
        return &m->entries[idx].val;                                           \
      }                                                                        \
      idx = (idx + 1) & mask;                                                  \
    }                                                                          \
    return NULL;                                                               \
  }                                                                            \
                                                                               \
  static inline bool Name##_contains(const Name *m, K key) {                   \
    return Name##_get(m, key) != NULL;                                         \
  }                                                                            \
                                                                               \
  static inline bool Name##_erase(Name *m, K key) {                            \
    if (m->cap == 0)                                                           \
      return false;                                                            \
    size_t mask = m->cap - 1;                                                  \
    size_t idx = (size_t)HashFn(key) & mask;                                   \
    while (m->entries[idx].state != 0) {                                       \
      if (m->entries[idx].state == 1 && EqFn(m->entries[idx].key, key)) {      \
        m->entries[idx].state = 2;                                             \
        m->size--;                                                             \
        return true;                                                           \
      }                                                                        \
      idx = (idx + 1) & mask;                                                  \
    }                                                                          \
    return false;                                                              \
  }                                                                            \
                                                                               \
  static inline void Name##_clear(Name *m) {                                   \
    if (m->entries)                                                            \
      memset(m->entries, 0, m->cap * sizeof(Name##_Entry));                    \
    m->size = 0;                                                               \
    m->used = 0;                                                               \
  }                                                                            \
                                                                               \
  static inline void Name##_free(Name *m) {                                    \
    free(m->entries);                                                          \
    m->entries = NULL;                                                         \
    m->size = m->used = m->cap = 0;                                            \
  }
