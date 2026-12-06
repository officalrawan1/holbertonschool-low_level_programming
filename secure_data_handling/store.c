#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - Initializes the store
 * @st: Store to initialize
 */
void store_init(store_t *st)
{
    if (st)
        st->head = NULL;
}

/**
 * node_create - Creates a store node
 * @s: Session to store
 *
 * Return: New node or NULL
 */
static node_t *node_create(session_t *s)
{
    node_t *n;

    n = malloc(sizeof(*n));
    if (!n)
        return (NULL);

    n->sess = s;
    n->next = NULL;

    return (n);
}

/**
 * store_add - Adds a session to the store
 * @st: Store
 * @s: Session to add
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
    node_t *n;
    node_t *cur;

    if (!st || !s || !s->id)
        return (0);

    cur = st->head;
    while (cur)
    {
        if (cur->sess && cur->sess->id &&
            strcmp(cur->sess->id, s->id) == 0)
            return (0);
        cur = cur->next;
    }

    n = node_create(s);
    if (!n)
        return (0);

    n->next = st->head;
    st->head = n;

    return (1);
}

/**
 * store_get - Gets a session by ID
 * @st: Store
 * @id: Session identifier
 *
 * Return: Session or NULL
 */
session_t *store_get(store_t *st, const char *id)
{
    node_t *cur;

    if (!st || !id)
        return (NULL);

    cur = st->head;
    while (cur)
    {
        if (cur->sess && cur->sess->id &&
            strcmp(cur->sess->id, id) == 0)
            return (cur->sess);

        cur = cur->next;
    }

    return (NULL);
}

/**
 * store_delete - Deletes a session
 * @st: Store
 * @id: Session identifier
 * @out: Optional pointer to receive deleted session
 *
 * Return: 1 if deleted, 0 otherwise
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
    node_t *cur;
    node_t *prev;

    if (out)
        *out = NULL;

    if (!st || !id)
        return (0);

    prev = NULL;
    cur = st->head;

    while (cur)
    {
        if (cur->sess && cur->sess->id &&
            strcmp(cur->sess->id, id) == 0)
        {
            if (prev)
                prev->next = cur->next;
            else
                st->head = cur->next;

            if (out)
                *out = cur->sess;
            else
                session_destroy(cur->sess);

            free(cur);
            return (1);
        }

        prev = cur;
        cur = cur->next;
    }

    return (0);
}

/**
 * store_destroy - Destroys the store
 * @st: Store to destroy
 */
void store_destroy(store_t *st)
{
    node_t *cur;
    node_t *next;

    if (!st)
        return;

    cur = st->head;
    while (cur)
    {
        next = cur->next;
        session_destroy(cur->sess);
        free(cur);
        cur = next;
    }

    st->head = NULL;
}
