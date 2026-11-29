/**
 * @file clib/pixoo_protos.h
 * @brief Prototypes and reference of the pixoo.library functions.
 *
 * Written by hand (not by sfdc) because it is the documentation of the
 * functions; proto/pixoo.h, inline/pixoo.h and fd/pixoo_lib.fd are made
 * from sfd/pixoo_lib.sfd with "make headers". See libraries/pixoo.h for
 * an overview, the tags and the error codes.
 *
 * <b>Framebuffer:</b> the drawing functions only change the framebuffer
 * in memory, they never talk to the device. Coordinates outside the
 * display are clipped. Colours are 0xRRGGBB. Call PixooPush() to show
 * the framebuffer.
 *
 * Copyright (c) 2026 André Gewert <agewert@ubergeek.de>
 * Released under the MIT License, see LICENSE.
 */
#ifndef CLIB_PIXOO_PROTOS_H
#define CLIB_PIXOO_PROTOS_H

#include <exec/types.h>
#include <utility/tagitem.h>
#include <graphics/text.h>
#include <intuition/screens.h>
#include <libraries/pixoo.h>

/** @name Connection */
/** @{ */

/**
 * @brief Create a handle for a Pixoo device.
 *
 * Opens bsdsocket.library for the calling task, resolves the host name
 * and allocates the framebuffer (cleared to black). Does not contact the
 * device yet, so a wrong address shows up with the first command.
 *
 * @param host IP address ("192.168.1.50") or host name of the device; copied.
 * @param tags #PIXOOA_Port, #PIXOOA_Timeout, #PIXOOA_Size,
 *             #PIXOOA_RefreshLimit, #PIXOOA_ErrorPtr; may be NULL.
 * @return The handle, or NULL (reason in #PIXOOA_ErrorPtr). Free it with
 *         PixooClose() from the same task.
 */
struct PixooHandle *PixooOpenA(CONST_STRPTR host, struct TagItem *tags);

/**
 * @brief Varargs form of PixooOpenA().
 * @param host IP address or host name of the device.
 * @param tag1 First tag, the list ends with TAG_DONE.
 * @return The handle, or NULL.
 */
struct PixooHandle *PixooOpen(CONST_STRPTR host, Tag tag1, ...);

/**
 * @brief Free a handle: closes its bsdsocket.library and frees the
 *        framebuffer.
 * @param handle The handle; NULL is allowed.
 */
void PixooClose(struct PixooHandle *handle);

/**
 * @brief A short English text for an error code.
 * @param error A PIXOOERR_* code.
 * @return A static, read-only string (also for unknown codes).
 */
CONST_STRPTR PixooErrorString(LONG error);

/** @} */

/** @name Commands */
/** @{ */

/**
 * @brief Send any command to the device and return its answer.
 *
 * For commands the library has no function for, e.g.
 * <tt>{"Command":"Device/SetUTC","Utc":1762891200}</tt>. The answer's
 * "error_code" is checked like for every other command.
 *
 * @param handle The handle.
 * @param json The complete JSON object of the command.
 * @param[out] reply Receives the JSON answer, NUL-terminated (may be NULL).
 * @param replysize Size of @p reply in bytes, including the NUL.
 * @return #PIXOOERR_OK, #PIXOOERR_TOOBIG if the answer was truncated, or
 *         another error code.
 */
LONG PixooSendCommand(struct PixooHandle *handle, CONST_STRPTR json, STRPTR reply, LONG replysize);

/**
 * @brief Set the display brightness (Channel/SetBrightness).
 * @param handle The handle.
 * @param percent 0 to 100; clipped.
 * @return An error code.
 */
LONG PixooSetBrightness(struct PixooHandle *handle, LONG percent);

/**
 * @brief Switch the display on or off (Channel/OnOffScreen).
 * @param handle The handle.
 * @param on Non-zero to switch it on.
 * @return An error code.
 */
LONG PixooSetScreen(struct PixooHandle *handle, LONG on);

/**
 * @brief Select a channel (Channel/SetIndex).
 * @param handle The handle.
 * @param channel #PIXOOCH_FACES, #PIXOOCH_CLOUD, #PIXOOCH_VISUALIZER or
 *                #PIXOOCH_CUSTOM.
 * @return An error code.
 */
LONG PixooSetChannel(struct PixooHandle *handle, LONG channel);

/**
 * @brief Select a clock face (Channel/SetClockSelectId).
 *
 * The ids are those of Divoom's clock gallery, e.g. 182 for the default
 * face of the Pixoo 64.
 *
 * @param handle The handle.
 * @param id Id of the clock face.
 * @return An error code.
 */
LONG PixooSetClockFace(struct PixooHandle *handle, LONG id);

/**
 * @brief Read a numeric setting of the device (Channel/GetAllConf).
 *
 * A Pixoo 64 answers with "Brightness", "LightSwitch" (screen on/off),
 * "CurClockId", "RotationFlag", "MirrorFlag", "Time24Flag",
 * "TemperatureMode", "GyrateAngle", "ClockTime", "GalleryTime",
 * "SingleGalleyTime", "PowerOnChannelId" and "GalleryShowTimeFlag"; other
 * firmware versions may differ. The current channel is not included.
 *
 * @param handle The handle.
 * @param key Name of the JSON field (case sensitive).
 * @param[out] value Receives its value.
 * @return #PIXOOERR_OK, #PIXOOERR_NOTFOUND if the answer has no numeric
 *         field of that name, or another error code.
 */
LONG PixooGetConfigValue(struct PixooHandle *handle, CONST_STRPTR key, LONG *value);

/** @} */

/** @name Framebuffer */
/** @{ */

/**
 * @brief Fill the whole framebuffer with one colour.
 * @param handle The handle.
 * @param rgb The colour, 0xRRGGBB.
 */
void PixooFill(struct PixooHandle *handle, ULONG rgb);

/**
 * @brief Set one pixel.
 * @param handle The handle.
 * @param x Column, 0 is left.
 * @param y Row, 0 is top.
 * @param rgb The colour, 0xRRGGBB.
 */
void PixooSetPixel(struct PixooHandle *handle, LONG x, LONG y, ULONG rgb);

/**
 * @brief Read one pixel.
 * @param handle The handle.
 * @param x Column.
 * @param y Row.
 * @return Its colour, 0xRRGGBB; 0 outside the display.
 */
ULONG PixooGetPixel(struct PixooHandle *handle, LONG x, LONG y);

/**
 * @brief Draw a line (Bresenham), both ends included.
 * @param handle The handle.
 * @param x0 Start column.
 * @param y0 Start row.
 * @param x1 End column.
 * @param y1 End row.
 * @param rgb The colour, 0xRRGGBB.
 */
void PixooDrawLine(struct PixooHandle *handle, LONG x0, LONG y0, LONG x1, LONG y1, ULONG rgb);

/**
 * @brief Draw the outline of a rectangle; the corners may be given in
 *        any order and are included.
 * @param handle The handle.
 * @param x0 Column of one corner.
 * @param y0 Row of one corner.
 * @param x1 Column of the opposite corner.
 * @param y1 Row of the opposite corner.
 * @param rgb The colour, 0xRRGGBB.
 */
void PixooDrawRect(struct PixooHandle *handle, LONG x0, LONG y0, LONG x1, LONG y1, ULONG rgb);

/**
 * @brief Fill a rectangle; the corners may be given in any order and are
 *        included.
 * @param handle The handle.
 * @param x0 Column of one corner.
 * @param y0 Row of one corner.
 * @param x1 Column of the opposite corner.
 * @param y1 Row of the opposite corner.
 * @param rgb The colour, 0xRRGGBB.
 */
void PixooFillRect(struct PixooHandle *handle, LONG x0, LONG y0, LONG x1, LONG y1, ULONG rgb);

/**
 * @brief Direct access to the framebuffer.
 *
 * The buffer holds size x size pixels, row by row from the top left,
 * three bytes (R, G, B) per pixel. It may be changed freely; it belongs
 * to the handle and is freed by PixooClose().
 *
 * @param handle The handle.
 * @param[out] size Receives the width/height in pixels (may be NULL).
 * @return The framebuffer.
 */
UBYTE *PixooGetBuffer(struct PixooHandle *handle, LONG *size);

/**
 * @brief Show the framebuffer on the display (Draw/SendHttpGif).
 *
 * Sends the framebuffer as a single-frame picture, Base64-encoded (about
 * 16 KB for 64x64). Resets the device's picture counter before the first
 * picture and every #PIXOOA_RefreshLimit pictures (one more request).
 *
 * @param handle The handle.
 * @return An error code.
 */
LONG PixooPush(struct PixooHandle *handle);

/** @} */

/** @name Text */
/** @{ */

/**
 * @brief Draw text into the framebuffer in the current font.
 *
 * The current font is the built-in one unless PixooSetFont() set an
 * Amiga font. The built-in font is 5 pixels high above the baseline plus
 * one row for descenders, proportional with one pixel between characters;
 * the digits are all 3 pixels wide so that changing numbers (clocks) do
 * not move. It covers ASCII and the German umlauts, sharp s and degree
 * sign of ISO-8859-1; other characters are drawn as '?'.
 *
 * A newline ("\n") continues one line height (PixooFontHeight()) lower
 * at @p x. Only the pixels of the glyphs are set, the background stays.
 *
 * @param handle The handle.
 * @param x Left edge of the first character.
 * @param y Top edge of the text (built-in font: capitals take rows y to
 *          y+4; see PixooFontHeight() for the baseline).
 * @param text The text (ISO-8859-1).
 * @param rgb The colour, 0xRRGGBB.
 * @return Width of the widest line in pixels.
 */
LONG PixooDrawText(struct PixooHandle *handle, LONG x, LONG y, CONST_STRPTR text, ULONG rgb);

/**
 * @brief Width of text as PixooDrawText() would draw it in the current
 *        font, e.g. to centre it: <tt>x = (64 - PixooTextWidth(px, s)) / 2</tt>.
 *
 * Measured from the left edge to the right edge of the last glyph, so
 * trailing spaces do not count.
 * @param handle The handle.
 * @param text The text (ISO-8859-1).
 * @return Width of the widest line in pixels.
 */
LONG PixooTextWidth(struct PixooHandle *handle, CONST_STRPTR text);

/**
 * @brief Show text rendered and scrolled by the device itself
 *        (Draw/SendHttpText).
 *
 * The device draws the text over the picture last sent with PixooPush();
 * it does not show it on the clock faces or other channels, so push a
 * picture first. Every later PixooPush() removes all texts, so send them
 * after the picture. Text longer than the area scrolls by itself, without
 * further requests. Up to 20 texts (#PIXOOA_TextId) can be shown at once.
 * The device draws them in its own fonts (#PIXOOA_TextFont, 16 pixels
 * high), not in the font of PixooSetFont().
 *
 * @param handle The handle.
 * @param text The text (ISO-8859-1, sent as UTF-8; at most 511 bytes of UTF-8).
 * @param tags #PIXOOA_TextId, #PIXOOA_TextX, #PIXOOA_TextY,
 *             #PIXOOA_TextDir, #PIXOOA_TextFont, #PIXOOA_TextWidth,
 *             #PIXOOA_TextSpeed, #PIXOOA_TextColor, #PIXOOA_TextAlign;
 *             may be NULL.
 * @return An error code.
 */
LONG PixooSendTextA(struct PixooHandle *handle, CONST_STRPTR text, struct TagItem *tags);

/**
 * @brief Varargs form of PixooSendTextA().
 * @param handle The handle.
 * @param text The text.
 * @param tag1 First tag, the list ends with TAG_DONE.
 * @return An error code.
 */
LONG PixooSendText(struct PixooHandle *handle, CONST_STRPTR text, Tag tag1, ...);

/**
 * @brief Remove all texts shown with PixooSendTextA() (Draw/ClearHttpText).
 * @param handle The handle.
 * @return An error code.
 */
LONG PixooClearText(struct PixooHandle *handle);

/**
 * @brief Use an Amiga bitmap font for PixooDrawText() and PixooTextWidth().
 *
 * Any font from OpenFont() or OpenDiskFont() can be used, e.g.
 * SevenAlone.font 7 for small text or a large font for a clock:
 *
 * @code
 * struct TextAttr ta = { "SevenAlone.font", 7, 0, 0 };
 * struct TextFont *tf = OpenDiskFont(&ta);
 * if (tf) {
 *     PixooSetFont(px, tf);
 *     PixooDrawText(px, 1, 1, "12:34", 0xFFFFFF);
 *     PixooSetFont(px, NULL);
 *     CloseFont(tf);
 * }
 * @endcode
 *
 * The glyphs are read from the font's bitmap directly; proportional
 * fonts with their spacing and kerning work like with Text(). The style
 * of the font file is used as it is: no algorithmic bold, italic or
 * underline. Colour fonts are drawn in one colour (a pixel is set if it
 * is set in any of their planes).
 *
 * The font stays the caller's: keep it open until PixooSetFont() sets
 * another font or NULL, or until PixooClose().
 *
 * @param handle The handle.
 * @param font The font, or NULL for the built-in font.
 * @return The font set before (NULL for the built-in font).
 */
struct TextFont *PixooSetFont(struct PixooHandle *handle, struct TextFont *font);

/**
 * @brief Line height and baseline of the current font.
 * @param handle The handle.
 * @param[out] baseline Receives the row of the baseline, counted from
 *                      the top edge given to PixooDrawText() (may be NULL).
 * @return The line height in pixels (7 for the built-in font, whose
 *         baseline is 4).
 */
LONG PixooFontHeight(struct PixooHandle *handle, LONG *baseline);

/** @} */

/** @name Pictures */
/** @{ */

/**
 * @brief Draw a picture file into the framebuffer.
 *
 * Any picture the datatypes system can read (IFF ILBM, PNG, JPEG, BMP
 * and so on, depending on the installed datatypes) is fitted into a box,
 * by default the whole display, keeping its aspect ratio: larger pictures
 * are shrunk (averaging the pixels), smaller ones keep their size unless
 * #PIXOOA_ImageEnlarge is set. The picture is centred in the box. Pixels
 * with an alpha channel are blended over the framebuffer, so a picture
 * with transparency can be drawn over a background.
 *
 * GIF files are decoded by the library itself (the first frame, with its
 * transparency); they need no datatype.
 *
 * Nothing is sent; call PixooPush() to show the result. Colours come in
 * 24 bits from the datatype; palette pictures are converted, so no
 * colour remapping takes place.
 *
 * <b>Context:</b> must be called by a process (datatypes and file access
 * need DOS). Needs datatypes.library V39 and a picture.datatype V43 or
 * newer, as in AmigaOS 3.2, for pictures other than GIF. Large pictures
 * take a while on slow machines; Ctrl-C stops loading (#PIXOOERR_BREAK).
 *
 * @param handle The handle.
 * @param name The file name.
 * @param tags #PIXOOA_ImageX, #PIXOOA_ImageY, #PIXOOA_ImageWidth,
 *             #PIXOOA_ImageHeight, #PIXOOA_ImageEnlarge,
 *             #PIXOOA_SourceWidth, #PIXOOA_SourceHeight,
 *             #PIXOOA_SourceFrames; may be NULL.
 * @return An error code: #PIXOOERR_FILE if the file cannot be read,
 *         #PIXOOERR_FORMAT if it is no picture or broken,
 *         #PIXOOERR_NODATATYPES if datatypes are missing.
 */
LONG PixooLoadImageA(struct PixooHandle *handle, CONST_STRPTR name, struct TagItem *tags);

/**
 * @brief Varargs form of PixooLoadImageA().
 * @param handle The handle.
 * @param name The file name.
 * @param tag1 First tag, the list ends with TAG_DONE.
 * @return An error code.
 */
LONG PixooLoadImage(struct PixooHandle *handle, CONST_STRPTR name, Tag tag1, ...);

/**
 * @brief Play a GIF animation on the display.
 *
 * Decodes the frames like a web browser does (transparency, disposal
 * methods, interlacing), fits them into the box like PixooLoadImageA()
 * and sends them to the device as one animation (Draw/SendHttpGif with
 * several frames), which then loops it by itself. The frames are drawn
 * over the current framebuffer, which serves as background and stays
 * unchanged.
 *
 * The device plays at most 59 frames at one speed: longer animations
 * are thinned out (#PIXOOA_AnimMaxFrames), the speed is the average
 * delay of the file unless #PIXOOA_AnimSpeed is given. Each frame is one
 * request of about 16 KB, so sending takes a moment. Like PixooPush(), it
 * removes texts of PixooSendTextA().
 *
 * The whole file is loaded into memory, plus the composed frame in 4
 * bytes per pixel of the GIF's size.
 *
 * <b>Context:</b> must be called by a process. Only GIF files; other
 * formats give #PIXOOERR_FORMAT (show them with PixooLoadImageA() and
 * PixooPush()).
 *
 * @param handle The handle.
 * @param name The file name.
 * @param tags The tags of PixooLoadImageA() and #PIXOOA_AnimSpeed,
 *             #PIXOOA_AnimMaxFrames; may be NULL.
 * @return An error code.
 */
LONG PixooLoadAnimA(struct PixooHandle *handle, CONST_STRPTR name, struct TagItem *tags);

/**
 * @brief Varargs form of PixooLoadAnimA().
 * @param handle The handle.
 * @param name The file name.
 * @param tag1 First tag, the list ends with TAG_DONE.
 * @return An error code.
 */
LONG PixooLoadAnim(struct PixooHandle *handle, CONST_STRPTR name, Tag tag1, ...);

/** @} */

/** @name Time */
/** @{ */

/**
 * @brief Set the device's clock, normally to the Amiga's clock.
 *
 * Sends the time zone (Sys/TimeZone), then the time (Device/SetUTC) and,
 * with #PIXOOA_TimeHours, the hour mode (Device/SetTime24Flag). Without
 * tags the device gets the Amiga's time and the time zone of the Locale
 * preferences, so its clock faces show the same time as the Amiga.
 *
 * The device may also take the time from the internet by itself, which
 * can override a time set here. The device takes the time zone in the
 * notation of POSIX ("GMT-1" for #PIXOOA_TimeZone 60); the library
 * converts it.
 *
 * <b>Context:</b> must be called by a process (opens locale.library
 * when #PIXOOA_TimeZone is not given). Not in pixoo.library 1.0.
 *
 * @param handle The handle.
 * @param tags #PIXOOA_TimeUTC, #PIXOOA_TimeZone, #PIXOOA_TimeHours; may
 *             be NULL.
 * @return An error code; #PIXOOERR_ARGS for a time zone out of range.
 * @see PixooGetTime()
 */
LONG PixooSetTimeA(struct PixooHandle *handle, struct TagItem *tags);

/**
 * @brief Varargs form of PixooSetTimeA().
 * @param handle The handle.
 * @param tag1 First tag, the list ends with TAG_DONE.
 * @return An error code.
 */
LONG PixooSetTime(struct PixooHandle *handle, Tag tag1, ...);

/**
 * @brief Read the device's clock (Device/GetDeviceTime).
 *
 * Needs firmware 90107 or later; older firmware gives an error or
 * #PIXOOERR_NOTFOUND. Not in pixoo.library 1.0.
 *
 * @param handle The handle.
 * @param[out] utc Receives the time in seconds since 1.1.1970 UTC (may
 *                 be NULL).
 * @param[out] local Receives the device's local time as text, e.g.
 *                   "2026-11-29 18:30:00" (may be NULL); cut to fit.
 * @param size Size of @p local in bytes.
 * @return An error code.
 * @see PixooSetTimeA()
 */
LONG PixooGetTime(struct PixooHandle *handle, ULONG *utc, STRPTR local, LONG size);

/** @} */

/** @name Buzzer */
/** @{ */

/**
 * @brief Sound the device's buzzer (Device/PlayBuzzer).
 *
 * The buzzer sounds for @p on milliseconds, pauses for @p off
 * milliseconds and repeats that for @p total milliseconds. The device
 * plays it by itself; the function returns at once. A single beep:
 * on = total, off = 0.
 *
 * Needs firmware 90109 or later (Divoom's documentation). The limit of
 * 60 seconds is the library's, so no program can leave a buzzer
 * sounding by mistake. Not in pixoo.library 1.0.
 *
 * @code
 * PixooPlayBuzzer(px, 200, 0, 200);       // one short beep
 * PixooPlayBuzzer(px, 500, 500, 3000);    // beep three times
 * @endcode
 *
 * @param handle The handle.
 * @param on Milliseconds of sound in each cycle, 1 to 60000.
 * @param off Milliseconds of silence in each cycle, 0 to 60000.
 * @param total Milliseconds in all, 1 to 60000.
 * @return An error code; #PIXOOERR_ARGS for values out of range.
 */
LONG PixooPlayBuzzer(struct PixooHandle *handle, LONG on, LONG off, LONG total);

/** @} */

/** @name Tools
 *
 * The tools of the Divoom app: countdown, stopwatch, scoreboard and noise
 * meter. The device draws and runs them by itself. Not in pixoo.library
 * 1.0.
 */
/** @{ */

/**
 * @brief Start or stop the countdown (Tools/SetTimer).
 *
 * The firmware tested ignores a stop with a length of 0:00, so a stop
 * with 0 seconds is sent with a length of one second.
 *
 * @param handle The handle.
 * @param seconds Length of the countdown, 0 to #PIXOO_TIMER_MAX
 *                (sent as minutes and seconds).
 * @param start TRUE to start it, FALSE to stop it.
 * @return An error code; #PIXOOERR_ARGS for a length out of range.
 */
LONG PixooSetTimer(struct PixooHandle *handle, LONG seconds, LONG start);

/**
 * @brief Control the stopwatch (Tools/SetStopWatch).
 * @param handle The handle.
 * @param action #PIXOOWATCH_START, #PIXOOWATCH_STOP or #PIXOOWATCH_RESET.
 * @return An error code; #PIXOOERR_ARGS for another action.
 */
LONG PixooSetStopwatch(struct PixooHandle *handle, LONG action);

/**
 * @brief Show the scoreboard with two scores (Tools/SetScoreBoard).
 * @param handle The handle.
 * @param blue Score of the blue side, 0 to #PIXOO_SCORE_MAX.
 * @param red Score of the red side, 0 to #PIXOO_SCORE_MAX.
 * @return An error code; #PIXOOERR_ARGS for a score out of range.
 */
LONG PixooSetScoreboard(struct PixooHandle *handle, LONG blue, LONG red);

/**
 * @brief Start or stop the noise meter, which shows the loudness the
 *        device's microphone hears (Tools/SetNoiseStatus).
 *
 * @warning The Pixoo 64 firmware tested crashes and restarts when a
 *          picture is sent (PixooPush(), PixooSendAnim() ...) while the
 *          noise meter is on, and also after it was switched off again.
 *
 * @param handle The handle.
 * @param on TRUE to start it, FALSE to stop it.
 * @return An error code.
 */
LONG PixooSetNoiseMeter(struct PixooHandle *handle, LONG on);

/** @} */

/** @name Screens */
/** @{ */

/**
 * @brief Draw a screen, or part of it, into the framebuffer.
 *
 * Reads the screen's bitmap row by row and shrinks it into the box like
 * PixooLoadImageA(), keeping the proportions it has on the monitor
 * (#PIXOOA_ScreenAspect). Nothing is sent: call PixooPush() afterwards.
 * Called again and again, this mirrors a screen on the display.
 *
 * Planar screens (OCS, ECS, AGA) are read with ReadPixelArray8() and
 * their colour map, including Extra Halfbrite and HAM (HAM rows start
 * with colour 0 at #PIXOOA_ScreenLeft, so a part that does not begin at
 * the left edge may show wrong colours). Screens of graphics cards are
 * read with cybergraphics.library (also provided by Picasso96) in any
 * depth; without it, bitmaps deeper than 8 planes give #PIXOOERR_FORMAT.
 * The screen's bitmap includes the windows on it, as they are drawn
 * there; the mouse pointer is a sprite and missing. If the part has at
 * least four times as many rows as the picture on the display, only every
 * second row is read, which halves the time; a thin horizontal line may
 * then come and go as it moves.
 *
 * <b>Context:</b> must be called by a process. The caller keeps the
 * screen open during the call, e.g. with LockPubScreen(). Not in
 * pixoo.library 1.0.
 *
 * @code
 * struct Screen *scr;
 *
 * if ((scr = LockPubScreen(NULL))) {          // the default public screen
 *     PixooFill(px, 0);
 *     err = PixooDrawScreen(px, scr, TAG_DONE);
 *     UnlockPubScreen(NULL, scr);
 *     if (!err) err = PixooPush(px);
 * }
 * @endcode
 *
 * @param handle The handle.
 * @param screen The screen.
 * @param tags #PIXOOA_ScreenLeft, #PIXOOA_ScreenTop, #PIXOOA_ScreenWidth,
 *             #PIXOOA_ScreenHeight, #PIXOOA_ScreenAspect and the box tags
 *             of PixooLoadImageA(); may be NULL.
 * @return An error code; #PIXOOERR_ARGS for a part outside the screen.
 */
LONG PixooDrawScreenA(struct PixooHandle *handle, struct Screen *screen, struct TagItem *tags);

/**
 * @brief Varargs form of PixooDrawScreenA().
 * @param handle The handle.
 * @param screen The screen.
 * @param tag1 First tag, the list ends with TAG_DONE.
 * @return An error code.
 */
LONG PixooDrawScreen(struct PixooHandle *handle, struct Screen *screen, Tag tag1, ...);

/** @} */

#endif /* CLIB_PIXOO_PROTOS_H */
