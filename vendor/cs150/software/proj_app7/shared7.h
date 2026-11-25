#ifndef PROJ_SHARED7_H_
#define PROJ_SHARED7_H_

#include "types.h"


////// Shared C/ISR constants.
//WARN: MUST keep offsets SYNCHRONIZED with sharedN.s.inc constants:
//    :   Alternative is to use C preprocessor in GAS by calling "as"
//    :   indirectly through "gcc" and using capitol ".S" on asm src.
//    :   The ".S" suffix triggers the C preprocessor before assembly.
//    :   Use "#ifndef __ASSEMBLER__" to guard C specific code.

//NOTE: It can be important to surround #define values with parens...

//TODO: Consider using $gp as a "shared memory" pointer, AFTER
//    : appropriate initialization and compile/link settings to
//    : prevent GCC from ever using $gp (like for "small data").
//    : Consider using this GCC feature here to use $gp or other reg:
//    :   register void *ctx asm("$28");

#define DBG_UWAIT_MAX (0xCFFFFFF0u)
//#define DBG_UWAIT_MAX (0x0Fu)

// Basic constants:
#define K_CPU_HZ            (50000000u)
#define K_TIMER_HZ          (1u)
#define K_TIMER_CYC         (K_TIMER_HZ * K_CPU_HZ)

// Shared memory constants:
#define K_MAJOR_VERSION     7
#define K_MAGIC_VERSION     (0xFEDBEEF4u)
#define K_SHBUF_SIZEB       (0x0100u)
#define K_SHBUF_ROLLOVERB   (K_SHBUF_SIZEB - 1)

// Shared memory BASE and field offsets (for manual pointer arithmetic):
#define SM_BASE_ADDR      (0x50000000u)
#define SMO_magic1          (0x0000u)
#define SMO_majorvers       (0x0004u)
#define SMO_stash0          (0x0008u)
#define SMO_stash1          (0x000Cu)
#define SMO_stash2          (0x0010u)
#define SMO_stash3          (0x0014u)
#define SMO_state             (0x0018u)
#define SMO_flags             (0x001Au)
#define SMO_RTC_count       (0x001Cu)
#define SMO_seconds         (0x0020u)
#define SMO_clock           (0x0024u)
#define SMO_player_y          (0x0028u)
#define SMO_player_x          (0x002Au)
#define SMO_max_bouncers      (0x002Cu)
#define SMO_num_bouncers      (0x002Eu)
#define SMO_buff_size       (0x0030u)
#define SMO_buff_head       (0x0034u)
#define SMO_buff_tail       (0x0038u)
#define SMO_buff_data       (0x003Cu)
#define SMO_buff_last_byte  (SMO_buff_data + K_SHBUF_ROLLOVERB)
#define SMO_magic2          (SMO_buff_data + K_SHBUF_SIZEB)
#define SMO_PAST_END        (SMO_magic2 + 4)

// Shared memory data structure corresponding to the offsets defined above:
// These are all volatile because they may be accessed by both the main program and ISRs asynchronously.
struct SM_DATA {
    // 16-bit or otherwise "packed" members are indented below to stand out...
    volatile uint32_t magic1;               // K_MAGIC_VERSION
    volatile uint32_t majorvers;            // K_MAJOR_VERSION
    volatile uint32_t stash0, stash1, stash2, stash3;
    volatile uint16_t   state;
    volatile uint16_t   flags;
    volatile uint32_t RTC_count;
    volatile uint32_t seconds;
    volatile uint32_t clock;
    volatile int16_t    player_y;
    volatile int16_t    player_x;
    volatile uint16_t   max_bouncers;
    volatile uint16_t   num_bouncers;
    volatile uint32_t buff_size;            // K_SHBUF_SIZEB
    volatile uint32_t buff_head;
    volatile uint32_t buff_tail;
    volatile char       buff_data[K_SHBUF_SIZEB];
    volatile uint32_t magic2;               // K_MAGIC_VERSION
};

// Bit numbers (offsets?) for {SMO/SMA}_flags:
#define SMB_flags_pause     (0)
#define SMB_flags_notimer   (1)
#define SMB_flags_quit      (2)
#define SMB_flags_gravity   (3)
#define SMB_flags_sweeper   (4)
// Flag masks for testing or setting flags
#define SMM_flags_pause     ((uint16_t)(1u << SMB_flags_pause))
#define SMM_flags_notimer   ((uint16_t)(1u << SMB_flags_notimer))
#define SMM_flags_quit      ((uint16_t)(1u << SMB_flags_quit))
#define SMM_flags_gravity   ((uint16_t)(1u << SMB_flags_gravity))
#define SMM_flags_sweeper   ((uint16_t)(1u << SMB_flags_sweeper))
// Inverted flag masks, kept at 16-bits, for clearing flags
#define SMI_flags_pause     ((uint16_t)(~SMM_flags_pause))
#define SMI_flags_notimer   ((uint16_t)(~SMM_flags_notimer))
#define SMI_flags_quit      ((uint16_t)(~SMM_flags_quit))
#define SMI_flags_gravity   ((uint16_t)(~SMM_flags_gravity))
#define SMI_flags_sweeper   ((uint16_t)(~SMM_flags_sweeper))


// Fixed addresses shared between ISRs and main program
#define SM_BASE ((struct SM_DATA *)SM_BASE_ADDR)

//TODO: Define these ISR "entry points" during link (like GIOS)?
//NOTE: I believe long jumps are always used for fn-ptrs like this...
typedef void (*ISR_ENTRY_POINT)(void);
#define ISR_DO_INIT_VERSION     ((ISR_ENTRY_POINT)(0xC0000000))
#define ISR_DO_DISABLE_GLOBAL   ((ISR_ENTRY_POINT)(0xC0000010))
#define ISR_DO_DISABLE_ALL      ((ISR_ENTRY_POINT)(0xC0000020))


void SM_INIT7(struct SM_DATA *sm);

void uwrite_int8s_ISR(const char* src);
void uwait_ISR(void);

void uwrite_clock_ISR(uint32_t clk_bcd, uint32_t secs,
                        uint32_t frames, char* buf); // Caller ensures buf size

// This buffer is used to hold strings for output to UART (uwrite et.al.)
#define K_TBUF_SIZE (256)
extern char gTBUF[K_TBUF_SIZE]; // Can be confusing as to where this gets located

#endif // PROJ_SHARED7_H_
