#ifndef __COMPARATOR_H__
#define __COMPARATOR_H__

typedef bool (*Comparator)(void *, void *, void *);

bool same_address_comparator(void *left, void *right, void *context);

#endif
