#ifndef SMARTLAB_KEYPAD_CONFIG_H
#define SMARTLAB_KEYPAD_CONFIG_H

/* Four consecutive driven row pins; scanning selects one row low at a time. */
#define ROW0 16U /* P1.16 */
#define ROW1 17U /* P1.17 */
#define ROW2 18U /* P1.18 */
#define ROW3 19U /* P1.19 */
/* Four consecutive active-low column inputs; the nibble helpers require this ordering. */
#define COL0 20U /* P1.20 */
#define COL1 21U /* P1.21 */
#define COL2 22U /* P1.22 */
#define COL3 23U /* P1.23 */

#endif
