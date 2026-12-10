#ifndef EVENTS_H
#define EVENTS_H


typedef enum
{
    EVENT_NONE, // Nothing happened this frame, essentially a "Nothing command"
    EVENT_ATTACK, // S was pressed "Try to sword attack"
    EVENT_DEFEND, // D was pressed "Try to raise shield"
    EVENT_MAGIC, // M was pressed "Try to use magic"
    EVENT_ANIMATION_DONE, // an animation has finished so go back to idle
    EVENT_DIE, // health has hit 0 so go to the dead state
    EVENT_COUNT // not a real event and is just used for total count and for sizing loops and arrays
} Event;

#endif