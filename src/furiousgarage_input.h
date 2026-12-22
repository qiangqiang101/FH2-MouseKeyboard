/*
 * furiousgarage_input.h -- Furious Garage's input interface, for a keyboard and mouse mod (FH2 Mouse & Keyboard).
 *
 * Forzavista (walking round a car, its driver's seat) and the view page's gas read the controller with XInput, so a
 * mod's keys pressing the game's pad buttons don't reach them. This interface lets such a mod give them its keys and
 * the mouse instead:
 *
 *   const FuriousGarageInputApi* fg = (const FuriousGarageInputApi*)api->get_interface(FURIOUSGARAGE_INPUT_INTERFACE, 1);
 *   if (fg && fg->size >= sizeof(FuriousGarageInputApi)) fg->set_input(my_input);
 *
 * Each game frame Furious Garage's garage is up, it calls `my_input` once (on the game's thread) and adds what it gives
 * to the pad's. `wants` says, any time, what it would use now (FURIOUSGARAGE_WANTS_*). `takes` gives the pad buttons
 * (XInput bits) that are Furious Garage's own right now, as its pad layers take the controller's: the keys pressing
 * them should be given to it and not to the game (A in Forzavista works the part looked at; the game's A would take
 * the camera into the driver's seat).
 * Look up the interface after wait_for_mods. Members are only ever added at the end (size grows).
 */
#ifndef FURIOUSGARAGE_INPUT_H
#define FURIOUSGARAGE_INPUT_H

#include <stdint.h>

#define FURIOUSGARAGE_INPUT_INTERFACE "FuriousGarage.Input"

/* wants() */
#define FURIOUSGARAGE_WANTS_LOOK    0x1u /* the mouse looks round (held in the middle of the window, its moves given) */
#define FURIOUSGARAGE_WANTS_WALK    0x2u /* the left stick walks round the car: forward / back / left / right keys */
#define FURIOUSGARAGE_WANTS_GAS     0x4u /* the right trigger revs the engine: a gas key */
#define FURIOUSGARAGE_WANTS_BUTTONS 0x8u /* the menu keys' buttons (A, X, Y, LB, RB, d-pad left / right) */

typedef struct FuriousGarageInput {
    uint32_t size;      /* sizeof(FuriousGarageInput) as Furious Garage has it: fill only what fits */
    uint32_t buttons;   /* XInput's button bits held: A 0x1000, B 0x2000, X 0x4000, Y 0x8000, LB 0x100, RB 0x200, d-pad left 0x4, right 0x8 */
    float rt;           /* the right trigger, 0..1 */
    float lx, ly;       /* the left stick, -1..1: + right, + forward */
    float yaw, pitch;   /* how far to look round since the last call, radians: + right, + up */
} FuriousGarageInput;

typedef struct FuriousGarageInputApi {
    uint32_t size;
    uint32_t (*wants)(void);                               /* FURIOUSGARAGE_WANTS_*, 0 while none is up */
    uint32_t (*takes)(void);                               /* XInput button bits that are Furious Garage's now */
    void (*set_input)(void (*fn)(FuriousGarageInput* in)); /* the mod's input, asked once a frame; NULL to stop */
} FuriousGarageInputApi;

#endif /* FURIOUSGARAGE_INPUT_H */
