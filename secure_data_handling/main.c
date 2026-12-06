
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * trim_newline - Removes trailing newline
 * @s: Input string
 */
static void trim_newline(char *s)
{
    size_t n;

    if (!s)
        return;

    n = strlen(s);
    if (n > 0 && s[n - 1] == '\n')
        s[n - 1] = '\0';
}

/**
 * cmd_add - Adds a session
 */
static void cmd_add(store_t *st, char *id,
                    char *uid_s, char *data_s)
{
    unsigned int uid;
    session_t *s;

    if (!id || !uid_s || !data_s)
    {
        puts("NO");
        return;
    }

    uid = (unsigned int)strtoul(uid_s, NULL, 10);

    s = session_create(id, uid,
                       (const unsigned char *)data_s,
                       strlen(data_s));
    if (!s)
    {
        puts("NO");
        return;
    }

    if (!store_add(st, s))
    {
        session_destroy(s);
        puts("NO");
        return;
    }

    puts("OK");
}

/**
 * cmd_get - Gets a session
 */
static void cmd_get(store_t *st, char *id)
{
    session_t *s;

    if (!id)
    {
        puts("NOTFOUND");
        return;
    }

    s = store_get(st, id);
    if (!s)
    {
        puts("NOTFOUND");
        return;
    }

    printf("FOUND %s %u %lu\n",
           s->id ? s->id : "(null)",
           s->uid,
           (unsigned long)s->data_len);
}

/**
 * cmd_set - Updates session data
 */
static void cmd_set(store_t *st, char *id, char *data_s)
{
    session_t *s;

    if (!id || !data_s)
    {
        puts("NO");
        return;
    }

    s = store_get(st, id);
    if (!s)
    {
        puts("NO");
        return;
    }

    if (!session_set_data(s,
                          (const unsigned char *)data_s,
                          strlen(data_s)))
    {
        puts("NO");
        return;
    }

    puts("OK");
}

/**
 * cmd_del - Deletes a session
 */
static void cmd_del(store_t *st, char *id)
{
    if (!id)
    {
        puts("NO");
        return;
    }

    if (!store_delete(st, id, NULL))
    {
        puts("NO");
        return;
    }

    puts("OK");
}

/**
 * main - Command-driven secure store
 */
int main(void)
{
    store_t st;
    char line[512];
    char *cmd;
    char *a;
    char *b;
    char *c;

    store_init(&st);

    while (fgets(line, sizeof(line), stdin))
    {
        trim_newline(line);

        if (line[0] == '\0')
            continue;

        cmd = strtok(line, " ");
        if (!cmd)
            continue;

        if (strcmp(cmd, "ADD") == 0)
        {
            a = strtok(NULL, " ");
            b = strtok(NULL, " ");
            c = strtok(NULL, "");
            cmd_add(&st, a, b, c);
        }
        else if (strcmp(cmd, "GET") == 0)
        {
            a = strtok(NULL, " ");
            cmd_get(&st, a);
        }
        else if (strcmp(cmd, "SET") == 0)
        {
            a = strtok(NULL, " ");
            b = strtok(NULL, "");
            cmd_set(&st, a, b);
        }
        else if (strcmp(cmd, "DEL") == 0)
        {
            a = strtok(NULL, " ");
            cmd_del(&st, a);
        }
        else if (strcmp(cmd, "CLEAR") == 0)
        {
            store_destroy(&st);
            store_init(&st);
            puts("OK");
        }
        else if (strcmp(cmd, "EXIT") == 0)
        {
            break;
        }
        else
        {
            puts("NO");
        }
    }

    store_destroy(&st);
    return (0);
}

