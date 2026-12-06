#include "symbols.h"


/* actor_stepMoveVector 0x161040, 1120 bytes */
/* desc: Integrates the actor position by its movement vector, handling swing, friction and acceleration per axis. */
void actor_stepMoveVector(Actor *p, void *unused, unsigned char mode)
{
    unsigned char flags;
    int px, py, t;
    int lo, hi;
    flags = mode & 3;
    flags ^= (mode >> 6) & 3;

    if (p->moveFlagsX & 0x10) {
        char s;
        px = (p->posX << 16) + p->posFracX;
        s = p->swingRangeX < 0 ? -1 : 1;
        if (flags & 2) {
            px = px + s * (p->velX * 2);
        } else {
            px = px - s * (p->velX * 2);
        }
        p->swingOffsetX += p->velX * s;
        if (math_fabsf(p->swingRangeX) < math_fabsf(p->swingOffsetX / 65536)) {
            p->swingRangeX = -p->swingRangeX;
        }
        p->velX += p->accelX;
    } else {
        if (flags & 2) {
            p->posX += (short)(p->stepX * 2);
        } else {
            p->posX -= (short)(p->stepX * 2);
        }
        p->stepX = 0;
        px = (p->posX << 16) + p->posFracX;
        if (flags & 2) {
            px = px + p->velX * 2;
        } else {
            px = px - p->velX * 2;
        }
        if (p->moveFlagsX & 2) {
            p->velX = math_mulFixed16(p->velX, p->frictionX);
        } else if (p->moveFlagsX & 1) {
            p->velX += p->accelX;
        }
    }
    p->i050 = 0;
    p->posFracX = px % 65536;
    p->posX = px / 65536;
    if (px < 0 && p->posFracX > 0) {
        p->posFracX -= 0x10000;
    }

    if (p->moveFlagsY & 0x10) {
        char s;
        py = (p->posY << 16) + p->posFracY;
        s = p->swingRangeY < 0 ? -1 : 1;
        if (flags & 1) {
            py = py + s * (p->velY * 2);
        } else {
            py = py - s * (p->velY * 2);
        }
        p->swingOffsetY += p->velY * s;
        if (math_fabsf(p->swingRangeY) < math_fabsf(p->swingOffsetY / 65536)) {
            p->swingRangeY = -p->swingRangeY;
        }
        p->velY += p->accelY;
    } else {
        if (flags & 1) {
            p->posY += (short)(p->stepY * 2);
        } else {
            p->posY -= (short)(p->stepY * 2);
        }
        p->stepY = 0;
        py = (p->posY << 16) + p->posFracY;
        if (flags & 1) {
            py = py + p->velY * 2;
        } else {
            py = py - p->velY * 2;
        }
        if (p->moveFlagsY & 2) {
            p->velY = math_mulFixed16(p->velY, p->frictionY);
        } else if (p->moveFlagsY & 1) {
            p->velY += p->accelY;
        }
    }
    p->i054 = 0;
    p->posFracY = py % 65536;
    p->posY = py / 65536;

    if (p->useExtraFactor) {
        p->extraValue = math_mulFixed16(p->extraValue, p->extraFactor);
    } else {
        p->extraValue += p->extraDelta;
    }
}
