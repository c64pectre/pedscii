# Kernal

# Device Addresses

| Address | Device |
| :-:  | :- |
| 0 | KEYBOARD |
| 1 | DATASSETTE |
| 2 | RS232 |
| 3 | TEXT_SCREEN |
| 4-30 | SERIAL |
| 4-5 | PRINTER |
| 6-7 | PLOTTER |
| 8-30 | DISK |

## Kernal File I/O Errors

| Error | Description |
| :-:  | :- |
| 0 | NO_ERROR           |
| 1 | TOO_MANY_FILES     |
| 2 | FILE_OPEN          |
| 3 | FILE_NOT_OPEN      |
| 4 | FILE_NOT_FOUND     |
| 5 | DEVICE_NOT_PRESENT |
| 6 | NOT_INPUT_FILE     |
| 7 | NOT_OUTPUT_FILE    |
| 8 | MISSING_FILE_NAME  |
| 9 | BAD_DEVICE_NUMBER  |

## Kernal Serial I/O Errors

KERNAL_IO_ERROR_BIT_0_BIT              = 0
KERNAL_IO_ERROR_READ_TIMEOUT_BIT       = 1
KERNAL_IO_ERROR_SHORT_BLOCK_BIT        = 2
KERNAL_IO_ERROR_LONG_BLOCK_BIT         = 3
KERNAL_IO_ERROR_SECOND_PASS_BIT        = 4
KERNAL_IO_ERROR_CHKSUM_BIT             = 5
KERNAL_IO_EOI_BIT                      = 6
KERNAL_IO_ERROR_DEVICE_NOT_PRESENT_BIT = 7

KERNAL_OK                          = 0
KERNAL_IO_ERROR_READ_TIMEOUT       = %00000010      ; $02
KERNAL_IO_ERROR_SHORT_BLOCK        = %00000100      ; $04
KERNAL_IO_ERROR_LONG_BLOCK         = %00001000      ; $08
KERNAL_IO_ERROR_SECOND_PASS        = %00010000      ; $10
KERNAL_IO_ERROR_CHKSUM             = %00100000      ; $20
KERNAL_IO_EOI                      = %01000000      ; $40 BIT M ; BVS TRUE BVC FALSE
KERNAL_IO_ERROR_DEVICE_NOT_PRESENT = %10000000      ; $80
KERNAL_IO_ERROR_FRAMING            = %00000011      ; $03

# Kernal Routines Bottom Up

## setlfs

changed: A- X- Y- C- N- V- Z- la fa sa

## setnam

changed: A- X- Y- C- N- V- Z- fnlen fnadr fnadr+1

## clkhi

changed: A+ X- Y- C- N+ V- Z+
flow:
    clkhi
        A+ X- Y- C- N+ V- Z+

## clklo

changed: A+ X- Y- C- N+ V- Z+
flow:
    clklo
        A+ X- Y- C- N+ V- Z+

## datahi

changed: A+ X- Y- C- N+ V- Z+
flow:
    datahi
        A+ X- Y- C- N+ V- Z+

## datalo

changed: A+ X- Y- C- N+ V- Z+
flow:
    datalo
        A+ X- Y- C- N+ V- Z+

## scatn

changed: A+ X- Y- C- N+ V- Z+
flow:
    scatn
        A+ X- Y- C- N+ V- Z+

## rsp232

changed: A- X- Y- C- N+ V- Z+
flow:
    rsp232
        A+ X- Y- C- N+ V- Z+

## dladlh

changed: A+ X+ Y- C- N+ V- Z+
flow:
    dladlh
        A+ X- Y- C- N+ V- Z+
        clkhi
            A+ X- Y- C- N+ V- Z+
        datahi
            A+ X- Y- C- N+ V- Z+

## dlabye

changed: A+ X- Y- C- N+ V- Z+
flow:
    dlabye
        A- X- Y- C- N- V- Z-
        scatn
            A+ X- Y- C- N+ V- Z+
        dladlh
            A+ X- Y- C- N+ V- Z+

# debpia

changed: A+ X- Y- C+ N+ V- Z+
flow:
    debpia
        A+ C+ N+ Z+

# udst

changed: A+ X- Y- C- N+ V- Z+
flow:
    udst
        A+ N+ Z+

# readst

changed: A+ X- Y- C- N+ V- Z+
flow:
    readst
        A+ N+ Z+
        udst
            A+ X- Y- C- N+ V- Z+

# setmsg

changed: A+ X- Y- C- N+ V- Z+
flow:
    setmsg
        readst
            A+ X- Y- C- N+ V- Z+
            udst
                A+ X- Y- C- N+ V- Z+
# csberr
changed: A+ X- Y- C0 N+ V- Z+
flow:
    csberr
        udst
            A+ X- Y- C- N+ V- Z+
        C=0
        dlabye
            A+ X- Y- C- N+ V- Z+

# frmerr

changed: A+ X- Y- C0 N+ V- Z+
flow:
    A+ N+ Z+
    csberr
        A+ X- Y- C0 N+ V- Z+

# nodev

changed: A+ X- Y- C0 N+ V- Z+
flow:
    nodev
        A+ N+ Z+
        csberr
            A+ X- Y- C0 N+ V- Z+

## isour

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    isour
        datahi
            A+ X+ Y- C- N+ V- Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
        nodev
            A+ X- Y- C0 N+ V- Z+
        clkhi
            A+ X- Y- C- N+ V- Z+
        N+ V+ Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
        clklo
            A+ X- Y- C- N+ V- Z+
        A+ N+ Z+
        A+ N+ Z+
        N+ Z+
        C+ N+ Z+
        frmerr
            A+ X- Y- C0 N+ V- Z+
        C+ N+ Z+
        datalo
            A+ X- Y- C- N+ V- Z+
        datahi
            A+ X- Y- C- N+ V- Z+
        clkhi
            A+ X- Y- C- N+ V- Z+
        A+ N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        frmerr
            A+ X- Y- C0 N+ V- Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
notes:
    On error C=0

# w1ms

summary: Delay 1ms
changed: A+ X- Y- C- N+ V+ Z+
flow:
    w1ms
        A=A' X=X' Y=Y' C=C' N=N' V=V' Z=Z'
        A=X'
        X+ N+ Z+
        X+ N+ Z+
        X=X'

## isoura

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    isoura
        clklo
            A+ X- Y- C- N+ V- Z+
        datahi
            A+ X- Y- C- N+ V- Z+
        w1ms
            A+ X- Y- C- N+ V+ Z+
        isour
            A+ X- Y- C+ N+ V+ Z+
notes:
    On error C=0

# acptr

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    acptr
        A+ N+ Z+
        clkhi
            A+ X- Y- C- N+ V- Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
        A+ N+ Z+
        A+ N+ Z+
        datahi
            A+ X- Y- C+ N+ V- Z+
        A+ N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        debpia
            A+ X- Y- C+ N+ V- Z+
        A+ N+ Z+
        A+ N+ Z+
        csberr
            A+ X- Y- C0 N+ V- Z+
        datalo
            A+ X- Y- C+ N+ V- Z+
        clkhi
            A+ X- Y- C+ N+ V- Z+
        A+ N+ Z+                        ; $40 EOI
        udst
            A+ X- Y- C- N+ V- Z+
        N+ Z+
        A+ N+ Z+
        N+ Z+
        N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        A+ N+ Z+
        N+ Z+
        A+ N+ Z+
        N+ Z+
        datalo
            A+ X- Y- C+ N+ V- Z+
        N+ V+ Z+
        dladlh
            A+ X- Y- C+ N+ V- Z+
        A+ N+ Z+
        C=0

# chrin / basin / (ibasin) / nbasin

serial:
    changed: A+ X- Y- C+ N+ V+ Z+
    flow:
        nbasin
            A+ N+ Z+
            N+ Z+
            A+ N+ Z+
            C+
            acptr
                A+ X- Y- C+ N+ V+ Z+

keyboard:
    changed: A+ X- Y- C0 N+ V+ Z+
    flow:
        nbasin
            dfltn
                A+ N+ Z+
                A+ N+ Z+
                A+ N+ Z+
                loop5
                    C=0 X- Y-
                    A+ N+ Z+
                    A+ N+ Z+
                    A+ N+ Z+
                    C+ A+ N+ Z+
                    N+ V+ Z+
                    A+ N+ Z+
                    A+ N+ Z+
                    N+ Z+
                    qtswc
                        N+ Z+
                        A+ N+ Z+
                        A+ N+ Z+
                        A+ N+ Z+
                    A+ N+ Z+
                    A+ N+ Z+
                    N+ Z+
                    N+ Z+
                    A+ N+ Z+
                    A+ N+ Z+
                    N+ Z+
                    A+ N+ Z+
                    C=0

## listn

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    listn
        A+ N+ Z+
        rsp232
            A- X- Y- C- N+ V- Z+
        N+ V+ Z+
        C+
        isour
            A+ X- Y- C+ N+ V+ Z+
        datahi
            A+ X- Y- C+ N+ V- Z+
        clkhi
            A+ X- Y- C+ N+ V- Z+
        isoura
            A+ X- Y- C+ N+ V+ Z+

## secnd

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    secnd
        isoura
            A+ X- Y- C+ N+ V+ Z+
        scatn
            A+ X- Y- C- N+ V- Z+

## ciout

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    ciout
        N+ V+ Z+
        C+
        A+ C+ N+ Z+
        pha
            isour
                A+ X- Y- C+ N+ V+ Z+
        pla A- X- Y- C+ N+ V+ Z+
        C0

## list1

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    list1
        pha
            N+ V+ Z+
            C1
            A+ N+ Z+
            isour
            A+ N+ Z+
            A+ N+ Z+
        pla
        datahi
            A+ X- Y- C+ N+ V- Z+
        N+ Z+
        clkhi
            A+ X- Y- C+ N+ V- Z+
        A+ N+ Z+
        A+ N+ Z+
        isoura
            A+ X- Y- C+ N+ V+ Z+

## unlsn

changed: A+ X- Y- C+ N+ V+ Z+
flow:
    unlsn
        A+ N+ Z+
        list1
            A+ X- Y- C+ N+ V+ Z+
        scatn
            A+ X- Y- C- N+ V- Z+
        txa
            X+ N+ Z+
            X+ N+ Z+
        tax N+ Z+
        clkhi
            A+ X- Y- C+ N+ V- Z+
        datahi
            A+ X- Y- C+ N+ V- Z+

## cunlsn

changed: A+ X- Y- C0 N+ V+ Z+
flow:
    cunlsn
        unlsn
            A+ X- Y- C+ N+ V+ Z+
        C=0

## openi

changed: A+ X- Y+ C+ N+ V+ Z+
flow:
    openi
        A+ N+ Z+
        Y+ N+ Z+
        A+ N+ Z+
        status=0
        A+ N+ Z+
        listn
        A+ N+ Z+
        A+ N+ Z+
        secnd
        A+ N+ Z+
        ...


## open / (iopen) / nopen

changed: A+ X- Y+ C+ N+ V+ Z+
flow:
    serial:
        nopen
            openi
                A+ X- Y+ C+ N+ V+ Z+
            listn
                A+ X- Y- C+ N+ V+ Z+
            secnd
                A+ X- Y- C+ N+ V+ Z+
            ciout
                A+ X- Y- C+ N+ V+ Z+
            cunlsn
                A+ X- Y- C0 N+ V+ Z+

## jz100

changed: A+ X- Y- C- N+ V- Z+
flow:
    jz100
        A+ N+ Z+

## jltlk

changed: A- X+ Y- C+ N+ V- Z+
flow:
    jltlk
        X+ N+ Z+
        X+ N+ Z+
        C+ N+ Z+ 

## close / nclose

summary: close file
in:
  A: File number
out:
  C=0: OK  Never fails
changed: A+ X+ Y- C+ N+ V+ Z+
flow:
    serial:
        nclose
            jltlk
                A- X+ Y- C+ N+ V- Z+
            jz100
                A+ X- Y- C- N+ V- Z+
            jx120  ; Serial
                clsei
                    listn
                    secnd
                    unlsn

## lookup

out:
    status = 0
changed: A+ X+ Y- C+ N+ V- Z+ status
flow:
    lookup
        A+ N+ Z+
        A+ N+ Z+
        jltlk
            A- X+ Y- C+ N+ V- Z+

## jx330

changed:
flow:
    jx330
        X+ N+ Z+
        talk
        A+ N+ Z+
        tkatn
        tksa
        A+ N+ Z+
        N+ V+ Z+
        error5

## chkin / (ichkin) / nchkin

summary: Open channel for input
in:
    X: File number/handle
out:
    C:
        0: OK
        1: ERROR
changed: A+ X+ Y+ C+ N+ V+ Z+
notes:
    Device 0 (keyboard) and device 3 (screen) require no file handle
    and are handled separate.
flow:
    serial:
        nchkin
            lookup
                A+ X+ Y- C+ N+ V- Z+
            error3
                clrch
                A=3 X+ Y+ C0 N+ V+ Z+
            jz100
                A+ X- Y- C- N+ V- Z+
            A+ N+ Z+
            N+ Z+
            jx330





################################################################################
# TODO










## CHROUT

name: chrout
summary: Put character in `A` to output channel (device) `dflto`.
in:
    A: Character to output
    dflto:  channel (device):
        0: invalid
        1: cassette #1
        2: RS232
        3: screen
        4..31: serial bus
out:
    C=0: OK
    status |= $80: Fail
changed:
    A+  X+ Y+
    V+  if serial

chrout = bsout --> [ibsout] --> nbsout
nbsout
    ? dflto
        dflto = 3 --> prt      ; SCREEN
        dflto = 1              ; TAPE
        dflto = 2              ; RS232
        dflto >= 3 --> ciout   ; SERIAL: printer, disk

        ciout




# CHKOUT

summary: Open channel for output
in:
  X: File Handle
out:
    C=0  OK
        dflto = X
        A = X
        fa = File Address (device number) of file handle `X`
        status = 0
    C=1  ERROR
            A: Error number:
                3: file not open
                5: device not present
                7: not output file
            possibly status != 0




## CLALL

summary: Close all files. Also does CLRCHN

## CLRCHN

summary: Clear channel
in:
out:
changed:
    A+ X+ Y- C+
    V+? if serial
notes:
    Untalks if input (`dfltn`) is from serial
    Unlistens if output (`dflto`) is to serial
    Set input to keyboard (dfltn = 0)
    Set output to screen (dflto = 3)
    There is no OK/ERROR indication; you cannot use C. Basically, it never fails.
    If you CLOSE, then no need to call this.

clrch -> [iclrch] -> nclrch
    dflto > 4 --> unlsn
    dfltn > 4 --> untlk
    dflto := 3              ; screen
    dfltn := 0              ; keyboard

## OPEN

summary: Open file
in:
out:
    C:
        C=0: OK
            If no file name, then always out: C=0
            If device = 0 (keyboard), then always out C=0
            If device = 3 (screen), then always out C=0
        C=1: ERROR
            A: Error code
changed: A+ X+ Y+ C+ N+ V+ Z+

###

KERNAL_READST

summary: Read I/O (serial) status
out:
  A: Status
  N: +
  Z: +
notes:
  Status is at address ZPKERNAL_STATUS = $90.
  On return you do not have to compare `A`, has already been done for you.





