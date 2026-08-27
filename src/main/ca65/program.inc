;    PEDSCII: Editor for the Commodore.
;    Copyright (C) 2025  C64PECTRE
;
;    This program is free software: you can redistribute it and/or modify
;    it under the terms of the GNU General Public License as published by
;    the Free Software Foundation, either version 3 of the License, or
;    (at your option) any later version.
;
;    This program is distributed in the hope that it will be useful,
;    but WITHOUT ANY WARRANTY; without even the implied warranty of
;    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
;    GNU General Public License for more details.
;
;    You should have received a copy of the GNU General Public License
;    along with this program.  If not, see https://www.gnu.org/licenses/.
;
;    Contact: https://github.com/c64pectre/pedscii/ create an issue

; notes:
;   original memory layout:
;     $1800-$367F CODE
;     $3680-$38FF DATA
;     $3900-$73FF EDIT BUFFERS 1
;     $7400-$74ff OUR TEXT SCREEN
;     $7500-$7FFF ?
;     $8000-$BFFF EDIT BUFFERS 2
;     $C000-$CFFF ?
;     $D000-$DFFF IO
;     $E000-$FFFF KERNAL ROM
;
; New memory layout:
; +----------------+------------+-----------------------------------------------------------------+--------------------------------------+
; | From .. To     | Size       | Labels From .. To                                               | Description                          |
; +----------------+------------+-----------------------------------------------------------------+--------------------------------------+
; | $0000 .. $00FF | $100 = 256 | __ZEROPAGE_START__    .. __ZEROPAGE_START__ + __ZEROPAGE_SIZE__ | Zero page                            |
; | $0801 .. $27DD |            | __PROGRAM_MEM_START__ .. __PROGRAM_MEM_LAST__                   | Program                              |
; | $2800 .. $CFFF |            | EDIT_BUFFERS_1_FIRST_PAGE<<8 .. EDIT_BUFFERS_2_LAST_PAGE<<8+$FF | EDIT BUFFERS 1                       |
; | $D000 .. $FFFF |            | EDIT_BUFFERS_1_FIRST_PAGE<<8 .. EDIT_BUFFERS_2_LAST_PAGE<<8+$FF | EDIT BUFFERS 2 under IO & KERNAL ROM |
; +----------------+------------+-----------------------------------------------------------------+--------------------------------------+

;
; Boolean values
;
; notes:
;   You can test a variable `M` without changing any register:
;     bit M
;     bpl FALSE_BRANCH
;     bmi TRUE_BRANCH
;   You can change value without changing any register:
;     * From `FALSE` to `TRUE`:
;         dec M
;     * From `TRUE` to `FALSE`:
;         inc M

;
; Size of basic types
;

SIZEOF_BYTE = 1
SIZEOF_WORD = 2
SIZEOF_ADDR = 2

;
; Boolean values
;

FALSE = 0
TRUE  = $FF

;
; Edit buffers
;

; We have got 10 edit buffers:
; 0   Main
; 1   Paste
; 2-9 User defined
BUFFER_TABLE_SIZE = 10

BUFFER_INDEX_MAIN = 0
BUFFER_INDEX_PASTE = 1
BUFFER_INDEX_CUSTOM_FIRST = 2

;;; summary: Maximum length of buffer name (including nul terminator)
BUFFER_NAME_MAX_LENGTH = 8

;
; Memory areanas for edit buffers
;
EDIT_BUFFERS_1_FIRST_PAGE = >(__PROGRAM_MEM_LAST__ + $FF)   ; $27
EDIT_BUFFERS_1_LAST_PAGE  = $CE

EDIT_BUFFERS_2_FIRST_PAGE = $CF
EDIT_BUFFERS_2_LAST_PAGE  = $CF

; An edit buffer is a linked list of 256 byte blocks.

BLOCK_NONE = 0

;;; summary: Next block. 0 = none
BLOCK_OFFSET_NEXT = 0

;;; summary: Previous block? 0 = none
BLOCK_OFFSET_PREVIOUS = 1

;;; summary: Pointer (offset) within block to last character in use. There is a always nul byte at the end of the text.
;;; notes:
;;;   BLOCK.BLOCK_OFFSET_POINTER >= BLOCK_OFFSET_POINTER_MIN_VALUE = 3
BLOCK_OFFSET_POINTER = 2

BLOCK_OFFSET_POINTER_MIN_VALUE = 3

BLOCK_OFFSET_POINTER_MAX_VALUE = $FF

;;; summary: Maximum number of characters allowed in a line.
MAX_LINE_LENGTH = 240

;
; Screen
;

OUR_SCREEN_MIN_COL    = VIC_CHAR_MIN_COL                                        ; 0
OUR_SCREEN_MAX_COL    = VIC_CHAR_MAX_COL                                        ; 39
OUR_SCREEN_WIDTH      = VIC_CHAR_COLUMNS                                        ; 40
OUR_SCREEN_MIN_LINE   = VIC_CHAR_MIN_LINE                                       ; 0
OUR_SCREEN_MAX_LINE   = VIC_CHAR_MAX_LINE                                       ; 24
OUR_SCREEN_HEIGHT     = VIC_CHAR_LINES                                          ; 25

EDIT_PANEL_WIDTH      = OUR_SCREEN_WIDTH                                        ; 40
EDIT_PANEL_MIN_COLUMN = OUR_SCREEN_MIN_COL                                      ; 0
EDIT_PANEL_MAX_COLUMN = OUR_SCREEN_MAX_COL                                      ; 39
EDIT_PANEL_HEIGHT     = 24
EDIT_PANEL_FIRST_LINE = OUR_SCREEN_MIN_LINE                                     ; 0
EDIT_PANEL_LAST_LINE  = EDIT_PANEL_FIRST_LINE + EDIT_PANEL_HEIGHT - 1           ; 23

STATUS_COMMAND_PANEL_WIDTH      = OUR_SCREEN_WIDTH                              ; 40
STATUS_COMMAND_PANEL_MIN_COLUMN = OUR_SCREEN_MIN_COL                            ; 0
STATUS_COMMAND_PANEL_MAX_COLUMN = OUR_SCREEN_MAX_COL                            ; 39
STATUS_COMMAND_PANEL_HEIGHT = 1
STATUS_COMMAND_PANEL_FIRST_LINE = EDIT_PANEL_LAST_LINE + 1                      ; 24
STATUS_COMMAND_PANEL_LAST_LINE  = STATUS_COMMAND_PANEL_FIRST_LINE + STATUS_COMMAND_PANEL_HEIGHT - 1 ; 24
        .assert STATUS_COMMAND_PANEL_FIRST_LINE = 24, error
        .assert STATUS_COMMAND_PANEL_LAST_LINE <= OUR_SCREEN_HEIGHT, error
        .assert STATUS_COMMAND_PANEL_LAST_LINE = 24, error

MARGIN_LEFT   = 4
MARGIN_RIGHT  = 4
MARGIN_TOP    = 6
MARGIN_BOTTOM = 6

BUMP_LEFT   = EDIT_PANEL_MIN_COLUMN + MARGIN_LEFT + 1                           ; 5
BUMP_RIGHT  = EDIT_PANEL_MAX_COLUMN - MARGIN_RIGHT                              ; 35
BUMP_TOP    = EDIT_PANEL_FIRST_LINE + MARGIN_TOP + 1                            ; 7
BUMP_BOTTOM = EDIT_PANEL_LAST_LINE - MARGIN_BOTTOM                              ; 17
        .assert BUMP_LEFT = 5, error
        .assert BUMP_RIGHT = 35, error
        .assert BUMP_TOP = 7, error
        .assert BUMP_BOTTOM = 17, error

;;; summary: number of lines to go page down or up
PAGE_LINE_COUNT = 20

;;; summary: Blink delay in jiffies.
CURSOR_BLINK_DELAY = 20

;
; Screen (Video Matrix), Character Base, Color RAM
;

; VIC Bank
;
;   CIA_2_PRA $DD00
;     Bit 0..1: Select the position of the VIC-memory
;       %00, 0: Bank 3: $C000-$FFFF, 49152-65535
;       %01, 1: Bank 2: $8000-$BFFF, 32768-49151
;       %10, 2: Bank 1: $4000-$7FFF, 16384-32767
;       %11, 3: Bank 0: $0000-$3FFF, 0-16383 (standard)

OUR_VIC_BANK_BASE := VIC_BANK_0_BASE                        ; $0000
OUR_VIDEO_MATRIX_BASE := SCREEN_TEXT_RAM_BASE               ; $0400
OUR_VIDEO_MATRIX_SIZE := $800

OUR_COLOR_RAM_BASE := SCREEN_COLOR_RAM_BASE                 ; $D800
OUR_COLOR_RAM_SIZE := SCREEN_COLOR_RAM_SIZE                 ; $800

EDIT_PANEL_LAST_LINE_START_VM := OUR_VIDEO_MATRIX_BASE + EDIT_PANEL_LAST_LINE * VIC_CHAR_COLUMNS

EDIT_PANEL_BEFORE_LAST_LINE = EDIT_PANEL_LAST_LINE - 1
EDIT_PANEL_BEFORE_LAST_LINE_START_VM := OUR_VIDEO_MATRIX_BASE + EDIT_PANEL_BEFORE_LAST_LINE * OUR_SCREEN_WIDTH

; Address of start of status/command line in Video Memory (VM)
STATUS_COMMAND_PANEL_FIRST_LINE_START_VM := OUR_VIDEO_MATRIX_BASE + STATUS_COMMAND_PANEL_FIRST_LINE * OUR_SCREEN_WIDTH
; Address of start of status/command line in Color RAM (CR)
STATUS_COMMAND_PANEL_FIRST_LINE_START_CR := OUR_COLOR_RAM_BASE + STATUS_COMMAND_PANEL_FIRST_LINE * OUR_SCREEN_WIDTH

;
; Disk
;

; On secondary addresses for disk:
; 0     Load program
; 1     Save program
; 2-14  Sequential file read or write
; 15    Command channel

; DISK_CMD_FA                                               ; File Address (device) we take from ZPKERNAL_FA
DISK_CMD_FH = $0F                                           ; File Handle for disk commands
DISK_CMD_SA = $0F                                           ; Secondary Address (channel) for disk commands

; DISK_DATA_FA                                            ; File Address (device) we take from ZPKERNAL_FA
DISK_DATA_FH = $01                                        ; File Handle for disk/printer data
DISK_DATA_DOC_SA = $02                                    ; Secondary Address for loading and saving document
DISK_DATA_DIR_SA = $00                                    ; Secondary Address for loading directory (load as BASIC program)

;
; Table power of 10
;

TABLE_POWER_OF_10_LENGTH = 4

;;; summary: Number of digits handled by INT_TO_STRING / INT_TO_STRING_RESULT [0,9999]
INT_TO_STRING_DIGIT_COUNT = 4

LINE_MAX_DIGIT_COUNT = 4

COLUMN_MAX_DIGIT_COUNT = 3

;;; summary: Modes
;;; see-also: `G_MODE`.
;;; notes:
;;;   We use these values because:
;;;     1. We can use `bit` to check the value without changing any register:
;;;          bit G_MODE
;;;          bpl EDIT_BRANCH
;;;          bmi SELECT_BRANCH
;;;     2. We can change the value without changing any register:
;;;          From edit mode to select mode:
;;;            dec G_MODE
;;;          From select mode to edit mode:
;;;            inc G_MODE
MODE_EDIT   = 0
MODE_SELECT = $FF

STATUS_LINE_CONTENT_MODE_EDIT   = PETSCII_LATIN_LETTER_E
STATUS_LINE_CONTENT_MODE_SELECT = PETSCII_LATIN_LETTER_S

;
; Commands
;

CMD_KEY_SELECT_ALL    = PETSCII_CTRL_A        ; $01    1  <CTRL> + <A>
CMD_KEY_COMMAND_MODE  = PETSCII_STOP          ; $03    3  <RUN STOP> or <CTRL> + <C>
CMD_KEY_SPLIT_LINE    = PETSCII_RETURN        ; $0D   13  <RETURN>
CMD_KEY_COPY          = PETSCII_CTRL_P        ; $10   16  <CTRL> + <P>
CMD_KEY_CURSOR_DOWN   = PETSCII_CURSOR_DOWN   ; $11   17  <CRSR U D>
CMD_KEY_GO_BEGIN_LINE = PETSCII_HOME          ; $13   19  <HOME_CLR>
CMD_KEY_DELETE        = PETSCII_DELETE        ; $14   20  <INST DEL>
CMD_KEY_CURSOR_RIGHT  = PETSCII_CURSOR_RIGHT  ; $1D   29  <CRSR L R>
CMD_KEY_SELECT_MODE   = PETSCII_RUN           ; $83  131  <SHIFT> + <RUN STOP>
CMD_KEY_PAGE_DOWN     = PETSCII_F1            ; $85  133  <F1>
CMD_KEY_SEARCH_DOWN   = PETSCII_F3            ; $86  134  <F3>
CMD_KEY_GO_TOP        = PETSCII_F5            ; $87  135  <F5>
CMD_KEY_F7            = PETSCII_F7            ; $88  136  <F7>
CMD_KEY_PAGE_UP       = PETSCII_F2            ; $89  137  <SHIFT> + <F1> (<F2>)
CMD_KEY_SEARCH_UP     = PETSCII_F4            ; $8A  138  <SHIFT> + <F3> (<F4>)
CMD_KEY_GO_BOTTOM     = PETSCII_F6            ; $8B  139  <SHIFT> + <F5> (<F6>)
CMD_KEY_F8            = PETSCII_F8            ; $8C  140  <SHIFT> + <F7> (<F8>)
CMD_KEY_ADD_LINE      = PETSCII_SHIFT_RETURN  ; $8D  141  <SHIFT> + <RETURN>
CMD_KEY_CURSOR_UP     = PETSCII_CURSOR_UP     ; $91  145  <SHIFT> + <CRSR U D>
CMD_KEY_GO_END_LINE   = PETSCII_CLR           ; $93  147  <SHIFT> + <CLR HOME>
CMD_KEY_INSERT        = PETSCII_INSERT        ; $94  148  <SHIFT> + <INST DEL>
CMD_KEY_CURSOR_LEFT   = PETSCII_CURSOR_LEFT   ; $9D  157  <SHIFT> + <CRSR L R>
CMD_KEY_CUT           = PETSCII_CTRL_X        ; $BD  189  <CTRL> + <X>
CMD_KEY_PASTE         = PETSCII_CTRL_V        ; $BE  190  <CTRL> + <V>

CMD_NUMBER_NONE                    =  0
CMD_NUMBER_NOP                     =  1
CMD_NUMBER_COMMAND_MODE            =  2
CMD_NUMBER_TOGGLE_EDIT_SELECT_MODE =  3
CMD_NUMBER_CURSOR_RIGHT            =  4
CMD_NUMBER_CURSOR_LEFT             =  5
CMD_NUMBER_CURSOR_DOWN             =  6
CMD_NUMBER_CURSOR_UP               =  7
CMD_NUMBER_GO_BEGIN_LINE           =  8
CMD_NUMBER_GO_END_LINE             =  9
CMD_NUMBER_PAGE_DOWN               = 10
CMD_NUMBER_PAGE_UP                 = 11
CMD_NUMBER_GO_TOP                  = 12
CMD_NUMBER_GO_BOTTOM               = 13
CMD_NUMBER_SEARCH_DOWN             = 14
CMD_NUMBER_SEARCH_UP               = 15
CMD_NUMBER_SPLIT_LINE              = 16
CMD_NUMBER_ADD_LINE                = 17
CMD_NUMBER_DELETE                  = 18
CMD_NUMBER_INSERT                  = 19
CMD_NUMBER_SELECT_ALL              = 20
CMD_NUMBER_COPY                    = 21
CMD_NUMBER_CUT                     = 22
CMD_NUMBER_PASTE                   = 23
CMD_NUMBER_GET                     = 24
CMD_NUMBER_PUT                     = 25
CMD_NUMBER_GOTO                    = 26
CMD_NUMBER_CLEAR                   = 27
CMD_NUMBER_LIST                    = 28
CMD_NUMBER_QUIT                    = 29
CMD_NUMBER_DIR                     = 30
CMD_NUMBER_DISK                    = 31
CMD_NUMBER_F7                      = 32
CMD_NUMBER_F8                      = 33

;
; Exceptions
;

EXCEPTION_FIRST                           =  0
EXCEPTION_NONE                            =  0
EXCEPTION_OUT_OF_MEMORY                   =  1
EXCEPTION_NOT_ENOUGH_MEMORY               =  2
EXCEPTION_SEARCH_STRING_NOT_FOUND         =  3
EXCEPTION_COMMAND_NOT_FOUND               =  4
EXCEPTION_NO_SUCH_ELEMENT                 =  5
EXCEPTION_NO_MORE_FREE_BUFFERS            =  6
EXCEPTION_KERNAL_ERROR_TOO_MANY_FILES     =  7
EXCEPTION_KERNAL_ERROR_FILE_OPEN          =  8
EXCEPTION_KERNAL_ERROR_FILE_NOT_OPEN      =  9
EXCEPTION_KERNAL_ERROR_FILE_NOT_FOUND     = 10
EXCEPTION_KERNAL_ERROR_DEVICE_NOT_PRESENT = 11
EXCEPTION_KERNAL_ERROR_NOT_INPUT_FILE     = 12
EXCEPTION_KERNAL_ERROR_NOT_OUTPUT_FILE    = 13
EXCEPTION_KERNAL_ERROR_MISSING_FILE_NAME  = 14
EXCEPTION_KERNAL_ERROR_BAD_DEVICE_NUMBER  = 15
EXCEPTION_UNKNOWN_KERNAL_ERROR            = 16
EXCEPTION_IO_READ_ERROR                   = 17
EXCEPTION_IO_WRITE_ERROR                  = 18
EXCEPTION_LAST                            = 18
EXCEPTION_COUNT                           = 19
