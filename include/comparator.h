#ifndef __COMPARATOR_H__
#define __COMPARATOR_H__

typedef bool (*Comparator)(void *, void *);

bool same_address_comparator(void *left, void *right);

#endif
