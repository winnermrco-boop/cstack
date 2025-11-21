#ifndef CSTACK_H
#define CSTACK_H

#ifdef __cplusplus
extern "C" {
#endif

typedef int hstack_t;

hstack_t stack_new(void);
void stack_free(const hstack_t stack);
int stack_valid_handler(const hstack_t stack);
unsigned int stack_size(const hstack_t stack);
void stack_push(const hstack_t stack, const void* data_in, const unsigned int size);
unsigned int stack_pop(const hstack_t stack, void* data_out, const unsigned int size);

#ifdef __cplusplus
}
#endif

#endif // CSTACK_H



//////////