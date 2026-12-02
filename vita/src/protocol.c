#include "protocol.h"

#include <math.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

void vmon_stats_reset(VmonStats *s)
{
    if (!s)
        return;
    memset(s, 0, sizeof(*s));
    s->cpu = s->ctemp = s->ram = s->ramu = s->ramt = -1.0f;
    s->gpu = s->gtemp = s->vramu = s->vramt = s->gclk = -1.0f;
    s->up = s->down = s->disk = s->fps = -1.0f;
    s->ts = -1.0;
}

/* Un número vacío, incompleto o no finito => -1 (no disponible). */
static float parse_num(const char *v)
{
    char *end;
    float f;
    if (!v || !*v)
        return -1.0f;
    f = strtof(v, &end);
    return (end == v || *end || !isfinite(f)) ? -1.0f : f;
}

/* El timestamp también debe consumir todo el campo y ser finito/no negativo. */
static double parse_timestamp(const char *v)
{
    char *end;
    double value;
    if (!v || !*v)
        return -1.0;
    value = strtod(v, &end);
    return (end == v || *end || !isfinite(value) || value < 0.0)
        ? -1.0 : value;
}

static int copy_text_field(char *destination, size_t capacity, const char *value)
{
    size_t index;

    if (!destination || capacity == 0u || !value)
        return -1;
    for (index = 0u; value[index] != '\0'; ++index) {
        const unsigned char character = (unsigned char)value[index];
        if (character < 0x20u || character == 0x7fu)
            return -1;
    }
    strncpy(destination, value, capacity - 1u);
    destination[capacity - 1u] = '\0';
    return 0;
}

static void parse_cores(char *v, VmonStats *s)
{
    s->ncores = 0;
    while (*v && s->ncores < VMON_MAX_CORES) {
        char *comma = strchr(v, ',');
        if (comma)
            *comma = '\0';
        s->cores[s->ncores++] = parse_num(v);
        if (!comma)
            break;
        v = comma + 1;
    }
}

enum {
    FIELD_HOST = 1u << 0,
    FIELD_CPUN = 1u << 1,
    FIELD_GPUN = 1u << 2,
    FIELD_CORES = 1u << 3,
    FIELD_TS = 1u << 4,
    FIELD_CPU = 1u << 5,
    FIELD_CTEMP = 1u << 6,
    FIELD_RAM = 1u << 7,
    FIELD_RAMU = 1u << 8,
    FIELD_RAMT = 1u << 9,
    FIELD_GPU = 1u << 10,
    FIELD_GTEMP = 1u << 11,
    FIELD_VRAMU = 1u << 12,
    FIELD_VRAMT = 1u << 13,
    FIELD_GCLK = 1u << 14,
    FIELD_UP = 1u << 15,
    FIELD_DOWN = 1u << 16,
    FIELD_DISK = 1u << 17,
    FIELD_FPS = 1u << 18
};

int vmon_parse(const char *line, VmonStats *out)
{
    char buf[VMON_MAX_LINE];
    size_t len;
    char *p;
    VmonStats s;
    unsigned int seen_fields = 0u;

    if (!line || !out || strncmp(line, VMON_PREFIX, sizeof(VMON_PREFIX) - 1) != 0)
        return -1;
    len = strlen(line);
    if (len >= sizeof(buf))
        return -1;
    memcpy(buf, line, len + 1);
    while (len && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        buf[--len] = '\0';

    vmon_stats_reset(&s);
    p = buf + sizeof(VMON_PREFIX) - 1;
    while (*p) {
        char *semi = strchr(p, ';');
        char *eq;
        if (semi)
            *semi = '\0';
        eq = strchr(p, '=');
        if (eq) {
            char *k = p, *v = eq + 1;
            *eq = '\0';
            if (!strcmp(k, "host")) {
                if (seen_fields & FIELD_HOST) return -1;
                seen_fields |= FIELD_HOST;
                if (copy_text_field(s.host, sizeof(s.host), v) != 0) return -1;
            } else if (!strcmp(k, "cpun")) {
                if (seen_fields & FIELD_CPUN) return -1;
                seen_fields |= FIELD_CPUN;
                if (copy_text_field(s.cpu_name, sizeof(s.cpu_name), v) != 0) return -1;
            } else if (!strcmp(k, "gpun")) {
                if (seen_fields & FIELD_GPUN) return -1;
                seen_fields |= FIELD_GPUN;
                if (copy_text_field(s.gpu_name, sizeof(s.gpu_name), v) != 0) return -1;
            } else if (!strcmp(k, "cores")) {
                if (seen_fields & FIELD_CORES) return -1;
                seen_fields |= FIELD_CORES;
                parse_cores(v, &s);
            } else if (!strcmp(k, "ts")) {
                if (seen_fields & FIELD_TS) return -1;
                seen_fields |= FIELD_TS;
                s.ts = parse_timestamp(v);
            } else {
                static const struct { const char *k; size_t off; unsigned int bit; } keys[] = {
                    {"cpu", offsetof(VmonStats, cpu), FIELD_CPU},
                    {"ctemp", offsetof(VmonStats, ctemp), FIELD_CTEMP},
                    {"ram", offsetof(VmonStats, ram), FIELD_RAM},
                    {"ramu", offsetof(VmonStats, ramu), FIELD_RAMU},
                    {"ramt", offsetof(VmonStats, ramt), FIELD_RAMT},
                    {"gpu", offsetof(VmonStats, gpu), FIELD_GPU},
                    {"gtemp", offsetof(VmonStats, gtemp), FIELD_GTEMP},
                    {"vramu", offsetof(VmonStats, vramu), FIELD_VRAMU},
                    {"vramt", offsetof(VmonStats, vramt), FIELD_VRAMT},
                    {"gclk", offsetof(VmonStats, gclk), FIELD_GCLK},
                    {"up", offsetof(VmonStats, up), FIELD_UP},
                    {"down", offsetof(VmonStats, down), FIELD_DOWN},
                    {"disk", offsetof(VmonStats, disk), FIELD_DISK},
                    {"fps", offsetof(VmonStats, fps), FIELD_FPS},
                };
                size_t i;
                for (i = 0; i < sizeof(keys) / sizeof(keys[0]); i++) {
                    if (!strcmp(k, keys[i].k)) {
                        if (seen_fields & keys[i].bit) return -1;
                        seen_fields |= keys[i].bit;
                        *(float *)((char *)&s + keys[i].off) = parse_num(v);
                        break;
                    }
                }
                /* Claves desconocidas: se ignoran. */
            }
        }
        if (!semi)
            break;
        p = semi + 1;
    }

    *out = s;
    return 0;
}
