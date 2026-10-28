/* particle init: array of 100 {x,y,speed,scale,kind}, float loop with calls returning float in $f0 */
typedef struct {
    float x, y, spd, scale;
    unsigned char kind;
    char pad[3];
} Part;
typedef struct {
    Part parts[100];
    int  a;
    int  b;
} Emitter;

extern float FUN_0019f230(void);

void FUN_001541c0(Emitter *e)
{
    int i;
    Part *p = e->parts;
    e->a = 0;
    e->b = 180;
    for (i = 0; i < 100; i++) {
        p->y = FUN_0019f230() * 704.0f;
        p->x = FUN_0019f230() * 1536.0f;
        if (((int)(FUN_0019f230() * 5.0f) & 1) != 0) p->spd = 2.6f;
        else p->spd = 11.8f;
        p->scale = FUN_0019f230() * 2.0f + 0.5f;
        p->kind = (unsigned char)(FUN_0019f230() * 3.0f);
        p++;
    }
}
