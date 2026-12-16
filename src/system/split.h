/* the split frame as a task's own step and callback meet it: what each asks of
 * it, and the calls each makes for its draws. port.h declares the rest of the
 * non-matching code's part, and the comments here name some of that. frame.h
 * includes this header for the many sources that draw by FRAME_DRAWS, so a
 * change here compiles each of them again. a declaration only a few sources
 * need goes in port.h, which those include themselves */
#ifndef SYSTEM_SPLIT_H
#define SYSTEM_SPLIT_H
#ifdef NONMATCHING
#include <sg_xpt.h>

struct task;

/* the split frame, which 60 fps takes. a frame of play runs its steps as
 * SEGA's 30 fps runs them, and shows two pictures. the first is what step 0
 * drew, shown at the frame's middle vsync. the second follows the last step
 * and draws as SEGA's pause draws. a picture must change nothing a step
 * reads.
 *
 * frame_redrawing is TRUE while the port draws a picture the shipped frame
 * doesn't: the second picture's pass. to keep that rule, the pass keeps
 * rand()'s state and puts back each task's work after its callback. it puts
 * back a player's motion, record and shapes too. ahead of a callback it may
 * give the work's ang, pos and scl, and its tick, timer and vars, as the
 * task's last step found them, as present_draw says. the work it puts back
 * is the frame's last. across a callback it may hold a block the task
 * names by present_read as the task's last step found it, and it puts the
 * frame's last bytes back as that callback ends. across its callbacks it
 * holds each block present_found kept as the step that named it found it,
 * and puts the frame's last bytes back after them. while it is TRUE, SEGA's
 * entries that register a collision or make a particle do nothing. so do
 * those that play a sound, clear a touch or end a placement */
extern int frame_redrawing;
/* value as the second picture's pass draws it, where a draw the shipped game
 * makes on a frame's first step alone steps value on by step after it
 * draws: half a step back. the first picture showed value a step back, and
 * the next first picture shows it as the frame left it, so the pass shows
 * it halfway between the two. it gives value itself outside the pass, and
 * where value lies below half a step, as it does where the draw started it
 * over at 0 in the frame. value and step are floats, and step is above 0. a
 * draw passes it no value that a later step changes too, or that starts
 * over anywhere but 0. outside the pass it costs a test of frame_redrawing.
 * it reads value and step more than once */
#define HALFWAY_BACK(value, step)                                              \
    (frame_redrawing && (value) >= (step) * 0.5F ? (value) - (step) * 0.5F     \
                                                 : (value))
/* TRUE from a frame's first picture until the next frame's step 0 ends. a
 * next frame that runs no stage loop ends it at its own end. while it is
 * TRUE, the act's hook and the sound server run at each vsync */
extern int frame_split;
/* TRUE where frame_split is and step 1's models and sprite_draw_3d's
 * sprites draw for the second picture. it is FALSE where that picture may
 * take a camera pose between the first's and camera_work's. step 1's draws
 * take step 1's view, so they draw nothing then. the pass draws each task
 * step 0 drew for in their place, but for the sprites present.c refuses */
extern int frame_later_draws;
/* TRUE on a step whose draws reach a picture */
#define FRAME_DRAWS()                                                          \
    (frame_step == 0 || (frame_later_draws && frame_step == 1))
/* TRUE while the second picture's pass calls task's own callback and has
 * given its work the tick, the timer and the vars that task's last step
 * found. FALSE where the callback finds the frame's last of them, though its
 * pose may be the earlier one. a callback that steps the frame's last tick,
 * timer or vars back to what the last step drew does so only where it is
 * FALSE. a callback that draws another task through present_draw finds its
 * own answer again once that call returns */
int present_rewound(const struct task *task);
/* a step's call for its own task: in this frame the pass gives the task's
 * callback no earlier pose and none of the wider set, as present_draw names
 * them. a step calls it on each step where its task draws from a record the
 * pass can give no earlier value of, and the callback would show that
 * record a step past the work, as a Sky Deck shell's trail would lead the
 * shell. it does nothing for a task whose step present_run copies no work
 * around, and nothing in the pass. timer 1 stops across its writes */
void present_plain(void);
/* a game source's call for task, whose draws read bytes outside its work:
 * block, bytes long, as a floating item box's draw reads its panel's turn
 * from its record. the kind makes the call from task's own step ahead of
 * the step's draws, and from task's callback ahead of its reads: the draws
 * that follow read these bytes too. the second picture's pass can then
 * give the callback the block as the draws of task's last step would have
 * read it, as present_draw gives it the pose.
 *
 * the block takes the pose's rule, by a verdict of its own. on step 0 of a
 * frame keeping records, the step's watch keeps the block as the step's
 * first call finds it, with timer 1 stopped. task is armed for it where
 * each later call, and each of present_record's draws and each shadow of
 * that step, found it so, one of them a draw or a shadow, and the step
 * then changed it. so it is armed as a rule from the frame after the block
 * starts to change, and whatever the step does to the pose. on a later
 * step of a split frame, the call keeps the block of a task armed so, as
 * that step's draws would read it. in the pass, the call from task's own
 * callback exchanges the block with what task's last step kept, and
 * present_draw puts the frame's last bytes back as the callback ends,
 * whatever the callback wrote there after its call. a callback's write ahead
 * of the call stays, as its write to any other record does, and so does one
 * after a call where the pass gives no block, as below. so a callback writes
 * nothing there that a step reads: what it works out for the picture alone
 * it keeps in locals.
 *
 * block lies on a 4-byte boundary, and bytes is a multiple of 4. the caller
 * keeps block readable until the step that names it ends, and writable
 * until present_draw puts it back after the callback that names it.
 * present.c reads through no address past the frame that named it, so a
 * kind whose record is freed just makes no call. a step that frees the
 * record it named calls again first, with a null block. a task names one
 * block. a kind whose draws read more moving state than a block holds
 * calls present_plain.
 *
 * the block goes by its own verdict, beside the pose's and the wider set's, so
 * a task armed for its block alone finds the frame's last work whole and the
 * block as its last step's draws read it. the pass gives no block where
 * present_draw's tests leave task's callback nothing of its slot, as they
 * leave a player's, a task's with a child, or one's whose step or mode changed
 * in the frame. nor does it where the submode changed in the frame, where
 * task's last step made no call, where the callback names another block or
 * length than the steps did, or where a word of the block that changed
 * addresses RAM. it gives the block once a pass, to the first call of task's
 * callback that names it, and puts the frame's last bytes back as that call
 * ends. a call of task's callback made inside that one, as a callback that
 * call draws through present_draw may make, finds the block as that call has
 * it, and puts nothing back. a call after it finds the frame's last bytes. so
 * a callback that draws another task through present_draw may still name its
 * own block after that call, unless that call draws task again: the inner call
 * then takes the block, and puts the frame's last bytes back as it ends. a
 * block the steps can't keep is refused: a null or empty one, one off a 4-byte
 * boundary, a second one in a step, a later step's that step 0 didn't name,
 * and one that finds no room in the 2 KB a frame's blocks share. each of
 * these leaves the block as the frame left it, and the pose and the wider set
 * as present_draw gives them with no call. it does nothing but in task's own
 * step where present_run copies its work, and in task's own callback in the
 * pass: at 30 fps it returns after two tests */
void present_read(struct task *task, void *block, Uint32 bytes);
/* TRUE while the second picture's pass calls task's own callback. FALSE
 * outside the pass, and while another task's callback draws task, as
 * Twinkle Park's mirrors do. the pass puts a task's work back only around
 * its own call of the task's callback, so a callback that writes its work
 * for the picture tests this */
int present_drawing(const struct task *task);
/* the owned 3D draws' call before their work, begin TRUE, and after it,
 * begin FALSE. a game source calls it around a draw it adds to step 1 too.
 * the shipped game skips step 1's draws. on step 1 of a split frame, timer 1
 * stops from the outermost begin to its end. so timer 1 times the step for
 * SEGA's extra step as at 30 fps.
 *
 * a game source adds such a draw where FRAME_DRAWS says, so that the second
 * picture shows what the task's own step 1 found. it does so for a task
 * with no callback, whose step 0 draws the pass would replay. it does so
 * too for one that draws before it moves from a record the pass gives no
 * earlier value of. a model drawn between the calls keeps the pass off the
 * task: it calls no callback of the task's, and replays none of its step 0
 * models. a sprite njDrawSprite2D or njDrawSprite3D draws between them is
 * the second picture's own, as present_sprite says. njDrawSprite3D's stands
 * for each njDrawSprite3D sprite its task drew on step 0, and
 * njDrawSprite2D's for all the 2D its task drew there, where step 1 deletes
 * the task after it too. so the task draws between the calls each of those
 * it shows. 2D of another kind drawn between them is kept as any step 1's
 * 2D is, and shows twice. a write between the calls that a step reads stays
 * behind a test for step 0.
 * where FRAME_DRAWS is FALSE on step 1 the source draws nothing there, and
 * the pass draws the task by its callback or by the replay of its step 0
 * draws */
void present_untimed(int begin);
/* a step's call ahead of its writes to block, bytes long, where a task that
 * steps ahead of the caller's draws from those bytes, or the caller's own step
 * does ahead of those writes. the land draws its models' materials and UVs,
 * and the tasks that cycle and scroll them step behind it. Hedgehog Hammer's
 * machine draws its targets, and then moves them. such a draw shows the bytes
 * as the caller's step ahead of it left them. the second picture's pass
 * follows the frame's last step, so it would show each state the next first
 * picture shows. on a later step of a split frame, present_found keeps the
 * bytes as the step finds them, with timer 1 stopped. the pass's callbacks
 * find them in block, and the frame's last bytes go back as those callbacks
 * end, ahead of the pass's tail. a later step's calls take the place of an
 * earlier step's, and a later step that makes none leaves the pass none of
 * them, so the pass draws what the frame's last step found. where that step's
 * calls name the same bytes, the callbacks find each byte as the first call
 * that named it found it. it does nothing on step 0, while frame_split is
 * FALSE, or in the pass. it keeps the bytes too where present_second then
 * drops the frame's second picture.
 *
 * name only bytes whose every draw in the pass is by the callback of a task
 * that steps ahead of the caller's, or by the caller's own callback where
 * its step draws them ahead of its writes. the callback of a task behind it
 * would draw them a step short. a task ahead of it that draws on step 1
 * itself reads them there as the caller is about to find them, the bytes the
 * pass gives. the pass's replay of a task with no callback follows the
 * callbacks, and reads the frame's last bytes. a caller that names several
 * blocks makes its calls between present_untimed's begin and end, so that
 * timer 1 stops across them all on step 1. the caller keeps block valid
 * until the frame ends. the pass leaves the blocks of a task deleted since
 * as the frame left them. it leaves so too a block that finds no room in
 * STORE_DRAWS, where the blocks are kept: both pictures still show, and
 * present_figures counts the block */
void present_found(void *block, Uint32 bytes);

#endif
#endif
