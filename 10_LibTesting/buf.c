#include "buf.h"

void *buf_grow1(void *v, size_t element_size, ptrdiff_t count)
{
    struct buf *buffer;
    size_t maximum = (size_t)-1 - sizeof(struct buf);

    if (v != NULL) {
        buffer = buf_ptr(v);
        if (count > 0 && buffer->capacity + count > maximum / element_size) {
            goto fail;
        }
        buffer = realloc(buffer, sizeof(struct buf) +
                         element_size * (buffer->capacity + count));
        if (buffer == NULL) {
            goto fail;
        }
        buffer->capacity += count;
        if (buffer->size > buffer->capacity) {
            buffer->size = buffer->capacity;
        }
    } else {
        if ((size_t)count > maximum / element_size) {
            goto fail;
        }
        buffer = malloc(sizeof(struct buf) + element_size * count);
        if (buffer == NULL) {
            goto fail;
        }
        buffer->capacity = count;
        buffer->size = 0;
    }

    return buffer->buffer;

fail:
    BUF_ABORT;
    return NULL;
}
