/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/gpio.h"
#include  "pico/rand.h"
#include <string.h>
#include <malloc.h>
#include <strings.h>
#include <math.h>


#define CHAR_BIT 8

#define SER 2
#define RCK 3
#define SCK 4
#define _SCLR 5

#define HIGH true
#define LOW false

#define WAIT 0.000001
#define WAIT_IDO_MS -5 //must be minus  -10 //must be minus


#define N_LINE 329//MyLinesの行数
#define N_KETA 16
#define N_KETA_NIL N_KETA+1
#define NIL '\0'

#define N_SEGMENT 17//DO NOT TOUCH! 1ketano nakano segment no kazu
#define N_NOISE 18 //nashi mo fukumete 18 shurui no noise ga arimasu
//Here is GLOBAL area
//can't call functions to define a constant by using functions

static int timeup_bool;//using in timer_callback()
bool timer_callback();//timeup_bool wo false ni shimasu

uint32_t *MySegments;
uint32_t *MyDigits;//malloc de kaesareta memoriadoresu wo hozon
uint32_t *MyNoises;

char *_sLineNow;//現在繰り返し表示している行の中身
int _nLineNow=0;//現在繰り返している行

void printb();
void printb_32();
void printb2();
void printb2_32();
void printCharVariable();

//CAUTION N_LINES mo henhoushitekudasai
char MyLines[N_LINE][N_KETA_NIL] = {










































    " HELLO CQ 430   \0",
    "  FM 43c00MHz   \0",
    "JL1FQP  PRESENTS\0",
    "  FUCKING MUIC  \0",
    "   COUNTING UP  \0",
    "      N&1       \0",
    "HITSUJI BUNGAKU \0",
    "     YUUNAGI    \0",
    "      N&2       \0",
    "  HOMECOMINGS   \0",
    "     LAPSE      \0",
    "      N&3       \0",
    "  KESSOKU BAND  \0",
    "KOROGARUIWAKIMIN\0",
    "      N&4       \0",
    "     AIMYON     \0",
    "AIWOTSUTAETAIDAT\0",
    "      N&5       \0",
    "   YORUSHIKA    \0",
    "HACHIGATSU BOU T\0",
    "      N&6       \0",
    " CHIHARA MINORI \0",
    "   MICHISHIRUBE \0",
    "      N&7       \0",
    "      BISH      \0",
    "PROMISE THE STAR\0",
    "      N&8       \0",
    "     AIKO       \0",
    "    ERIASHI     \0",
    "      N&9       \0",
    "    AKASHIC     \0",
    "    8MM FILM    \0",
    "      N&10      \0",
    "      SPITZ     \0",
    "SAYONARADAISUKIN\0",
    "      N&11      \0",
    " JUDY AND MARY  \0",
    "      RADIO     \0",
    "      N&12      \0",
    " MATSU TAKAKO   \0",
    "   PRESENCE I   \0",
    "      N&13      \0",
    " OKAMURA TAKAKO \0",
    "     MISTRAL    \0",
    "      N&14      \0",
    "AWESOME CITY CLU\0",
    "   GOOD MORNING \0",
    "      N&15      \0",
    "THE BRILLIANT GR\0",
    " SONO SPEED DE  \0",
    "      N&16      \0",
    " OONUKI TAEKO   \0",
    "METROPOLITAN MUS\0",
    "      N&17      \0",
    " DO AS INFINITY \0",
    " HINOATARUBASHO \0",
    "      N&18      \0",
    "     CYMBALS    \0",
    "HIGHWAY STAR SPE\0",
    "      N&19      \0",
    "    GRAPEVINE   \0",
    "NAPLEWOMITESHINE\0",
    "      N&20      \0",
    "       4NA      \0",
    "      BURU      \0",
    "      N&21      \0",
    "MICHAEL JACKSON \0",
    "WANNA BE STARTIN\0",
    "      N&22      \0",
    "  RC SUCCESSION \0",
    "TRANGISTOR RADIO\0",
    "      N&23      \0",
    "THE FOLK CRUSADO\0",
    "KAETTEKITAYOPPAR\0",
    "      N&24      \0",
    "   THE TIMERS   \0",
    "      PEACE     \0",
    "      N&25      \0",
    "  UTADA HIKARU  \0",
    " FLAVOR OF LIFE \0",
    "      N&26      \0",
    "BELINDA CARLISLE\0",
    "RUNNAWAY HORSES \0",
    "      N&27      \0",
    " FUJIKO HEMING  \0",
    "  LA CAMPANELLA \0",
    "      N&28      \0",
    "STAR DUST REVIEW\0",
    "OMOIDENIKAWARUMA\0",
    "      N&29      \0",
    "GESUNOKIWAMIOTOM\0",
    "       MARU     \0",
    "      N&30      \0",
    "KUBOTA TOSHINOBU\0",
    "YORUNI DAKARETE \0",
    "      N&31      \0",
    "     ROXETTE    \0",
    "SLEEPING IN MY C\0",
    "      N&32      \0",
    "   UMAMUSUME    \0",
    "UMAPYOI DENSETSU\0",
    "      N&33      \0",
    "   REGAL LILY   \0",
    "  KIRAKIRANOHAI \0",
    "      N&34      \0",
    "CARRY PAMYU PAMY\0",
    " FASHION MONSTER\0",
    "      N&35      \0",
    "   KURAKI MAI   \0",
    "LOVE DAY AFTER T\0",
    "      N&36      \0",
    " KIKI VIVI LILY \0",
    "     LAZY       \0",
    "      N&37      \0",
    "      BIRD      \0",
    "      BEARS     \0",
    "      N&38      \0",
    "  SUGA SHIKAO   \0",
    "  GOGONO PARADE \0",
    "      N&39      \0",
    "     BASIA      \0",
    " NEW DAY FOR YOU\0",
    "      N&40      \0",
    "    OGURICAP    \0",
    "    INFINITY    \0",
    "      N&41      \0",
    "     VAUNDY     \0",
    "  FUKAKOURYOKU  \0",
    "      N&42      \0",
    "    IKUTA RIRA  \0",
    "     KOIKAZE    \0",
    "      N&43      \0",
    " PORNO GRAFFITTY\0",
    " HANEUMA RIDER  \0",
    "      N&44      \0",
    "     ULFULS     \0",
    "    ABAREDASU   \0",
    "      N&45      \0",
    "     PERFUME    \0",
    "      1MM       \0",
    "      N&46      \0",
    "     QURULI     \0",
    "    ROCKNROLL   \0",
    "      N&47      \0",
    " KOME KOME CLUB \0",
    "   ROMANHIKOU   \0",
    "      N&48      \0",
    "       U2       \0",
    "I STILL HAVENT F\0",
    "      N&49      \0",
    "      HIDE      \0",
    "BEAUTY AND STUPI\0",//MODIFY
    "      N&50      \0",
    "    HIDEYOSHI   \0",
    "      HERE      \0",
    "      N&51      \0",
    "    BON JOVI    \0",
    "  BAD MEDICINE  \0",
    "      N&52      \0",
    "     METALICA   \0",
    "THROUGH THE NEVE\0",
    "      N&53      \0",
    "      MR BIG    \0",//MODIFY
    "    UNDERTOW    \0",
    "      N&54      \0",
    "      TOTO      \0",
    "WAITING FOR YOUR\0",
    "      N&55      \0",
    "GLOVER WASHINGTO\0",
    "    TAKE FIVE   \0",
    "      N&56      \0",
    " JORGE MICHAEL  \0",
    "CARELESS WSHISPE\0",
    "      N&57      \0",
    "HIRAGA SACHI AND\0",
    "SHIROIHIKARINOAS\0",
    "      N&58      \0",
    "     AKB48      \0",
    "KOISURUFORTUNECO\0",
    "      N&59      \0",
    "     NIZIU      \0",
    "  STEP AND STEP \0",
    "      N&60      \0",
    "      DAOKO     \0",
    "      BANG!     \0",//??
    "      N&61      \0",
    "SABRINA CARPENTE\0",
    "    ESPRESSO    \0",
    "      N&62      \0",
    "   THE MARIAS   \0",
    " NO ONE NOTICED \0",
    "      N&63      \0",
    "      ZARD      \0",
    "GOOD-BYE MY LONE\0",//MODIFY
    "      N&64      \0",
    "    SUPERFLY    \0",
    "GOKUSAKISHIKIHEA\0",
    "      N&65      \0",
    "     YOASOBI    \0",
    "      IDLE      \0",
    "      N&66      \0",
    "     AC/DC      \0",//MODI
    "SHOT IN THE DARK\0",
    "      N&67      \0",
    "    FUJII KAZE  \0",
    "     HACHIKO    \0",
    "      N&68      \0",
    "      STUTS     \0",
    "     99 STEPS   \0",
    "      N&69      \0",
    "   LE SSERAFIM  \0",
    "     DIFFERENT  \0",
    "      N&70      \0",
    "THE YELLOW MONKE\0",
    "    CAT CITY    \0",
    "      N&71      \0",
    "  [ALEXANDROS]  \0",//MODI
    "    SNOW SOUND  \0",
    "      N&72      \0",
    "      MUQUE     \0",
    "   BLUE LIGHT   \0",
    "      N&73      \0",
    " HITSUJIBUNGAKU \0",
    "   DENPANOMACHI \0",
    "      N&74      \0",
    "    T A T U     \0",
    "ALL THE THINGS S\0",
    "      N&75      \0",
    "VANESSA CARLTON \0",
    "A THOUSAND MILES\0",
    "      N&76      \0",
    "    MAROON 5    \0",
    "    THIS LOVE   \0",
    "      N&77      \0",
    " SCISSOR SISTERS\0",
    "I DONT FEEL LIKE\0",
    "      N&78      \0",
    "      CLARIS    \0",
    "ASHITAHARUGAKITA\0",
    "      N&79      \0",
    "     YORUSHIKA  \0",
    "   MATASABUROU  \0",
    "      N&80      \0",
    "   KURENAZUMU   \0",
    "   LATERAL ARC  \0",
    "      N&81      \0",
    "ROSEMARY FAIRWET\0",
    "   FEEL BETTER  \0",
    "      N&82      \0",
    "     YEULE      \0",
    "      DUDU      \0",
    "      N&83      \0",
    "     SILEN      \0",
    "ASIAN KUNG-FU GE\0",//MODI
    "      N&84      \0",
    "    SAUCY DOG   \0",
    "      ITSUKA    \0",
    "      N&85      \0",
    "  DURAN DURAN   \0",
    " ORDINARY WORLD \0",
    "      N&86      \0",
    "VANISHING GIRL A\0",
    " WASHING MACHINE\0",
    "      N&87      \0",
    "SADISTIC MIKA BA\0",
    "TAIMUMACHINENION\0",
    "      N&88      \0",
    "  SAWADA KENJI  \0",
    "CASABLANCA DANDY\0",
    "      N&89      \0",
    "  SHIENA RINGO  \0",
    "MARUNOUCHISADIST\0",
    "      N&90      \0",
    "    IMAI MIKI   \0",
    "LUPIN3RD AINOTHE\0",
    "      N&91      \0",
    " THE DRIFFTERS  \0",
    "    GO WEST     \0",
    "      N&92      \0",
    "  YAIDA HITOMI  \0",
    "LIFES LIKE A LOV\0",
    "      N&93      \0",
    "     MADONNA    \0",
    "      VOGUE     \0",
    "      N&94      \0",
    " BUMP OF CHIKEN \0",
    "     ANSWER     \0",
    "      N&95      \0",
    "     COMPLEX    \0",
    "   BE MY BABY   \0",
    "      N&96      \0",
    "  ALESSIA CARA  \0",
    " GIRL NEXT DOOR \0",
    "      N&97      \0",
    "KAMISHIRAISHI MO\0",
    "    GANDHALA    \0",
    "      N&98      \0",
    "    CREEPHYP    \0",
    "     ABCDC      \0",
    "      N&99      \0",
    "      YUZU      \0",
    "KOKOROTSUTAUHANA\0",
    "      N&100     \0",
    "  DENKI GROOVE  \0",
    "    SHNGRI-LA   \0",//MODI
    "      N&101     \0",
    "    YUNG BLUD   \0",
    "    ZOMBIE      \0",
    "      N&102     \0",
    "AERO SMITH AND Y\0",
    "  MY ONLY ANGEL \0",
    "      N&103     \0",
    "      AC/DC     \0",
    "WHOLE LOTTA ROSI\0",
    "      N&104     \0",
    "RED HOT CHILLI P\0",
    "   BY THE WAY   \0",
    "      N&105     \0",
    "    NIRVANA     \0",
    "SMELLS LIKE TEEN\0",
    "      N&106     \0",
    "SMASHING PUMPKIN\0",
    "      1979      \0",
    "      N&107     \0",
    "      REANA     \0",
    "     UMBRELLA   \0",
    "      N&108     \0",
    "   ROBIN TICKE  \0",
    "  BLURRED LINES \0"

};

float MyLinesWait[N_LINE] = {



































































3.0,1.0,1.0,1.0,3.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0,
1.5,1.0,1.0

};//CAUSION!! NOT ZERO

int MyNoiseKeta[N_KETA] ={
    1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16
};

void set_MyDigits(uint32_t *aa) {
    //printf("set_MyDigits address %x %x\n",aa,aa+1);
    *(aa+ 0) = 0b00000000000000001000000000000000;
    *(aa+ 1) = 0b00000000000000000100000000000000;
    *(aa+ 2) = 0b00000000000000000010000000000000;
    *(aa+ 3) = 0b00000000000000000001000000000000;
    *(aa+ 4) = 0b00000000000000000000100000000000;
    *(aa+ 5) = 1024;
    *(aa+ 6) = 0b00000000000000000000001000000000;
    *(aa+ 7) = 0b00000000000000000000000100000000;
    *(aa+ 8) = 0b00000000000000000000000010000000;
    *(aa+ 9) = 0b00000000000000000000000001000000;
    *(aa+10) = 0b00000000000000000000000000100000;
    *(aa+11) = 0b00000000000000000000000000010000;
    *(aa+12) = 0b00000000000000000000000000001000;
    *(aa+13) = 0b00000000000000000000000000000100;
    *(aa+14) = 0b00000000000000000000000000000010;
    *(aa+15) = 0b00000000000000000000000000000001;
}


void set_MySegments(uint32_t *aa){
    *(aa+(int)' ') = 0b00000000000000000000000000000000;
    *(aa+(int)'A') = 0b00000000000000011110011110000000;
    //*(aa+(int)'A') = 0b00000000000000000001100001111111;
    *(aa+(int)'B') = 0b00000000000000011111100110100100;
    *(aa+(int)'C') = 0b00000000000000011001111000000000;
    *(aa+(int)'D') = 0b00000000000000011111100000100100;
    *(aa+(int)'E') = 0b00000000000000011001111110000000;
    *(aa+(int)'F') = 0b00000000000000011000011110000000;
    *(aa+(int)'G') = 0b00000000000000011011111010000000;
    *(aa+(int)'H') = 0b00000000000000000110011110000000;
    //*(aa+(int)'I') = 0b00000000000000011001100000100100;
    *(aa+(int)'I') = 0b00000000000000000000000000100100;
    *(aa+(int)'J') = 0b00000000000000000111110000000000;
    *(aa+(int)'K') = 0b00000000000000000000011100011000;
    //*(aa+'K') = 0b00000000000000000010011110010000;
    *(aa+(int)'L') = 0b00000000000000000001111000000000;
    *(aa+(int)'M') = 0b00000000000000000110011001010000;
    *(aa+(int)'N') = 0b00000000000000000110011001001000;
    *(aa+(int)'O') = 0b00000000000000011111111000000000;
    *(aa+(int)'P') = 0b00000000000000011100011110000000;
    *(aa+(int)'Q') = 0b00000000000000011111111000001000;
    *(aa+(int)'R') = 0b00000000000000011100011110001000;
    *(aa+(int)'S') = 0b00000000000000011011101111001000;
    *(aa+(int)'T') = 0b00000000000000011000000000100100;
    *(aa+(int)'U') = 0b00000000000000000111111000000000;
    *(aa+(int)'V') = 0b00000000000000000000011000010010;
    *(aa+(int)'W') = 0b00000000000000000110011000001010;
    *(aa+(int)'X') = 0b00000000000000000000000001011010;
    //*(aa+(int)'Y') = 0b00000000000000000000000001010100;
    *(aa+(int)'Y') = 0b00000000000000000111101110000000;
    *(aa+(int)'Z') = 0b00000000000000011001100000010010;
    *(aa+(int)'0') = 0b00000000000000011111111000010010;
    *(aa+(int)'1') = 0b00000000000000000110000000010000;
    *(aa+(int)'2') = 0b00000000000000011101110110000000;
    *(aa+(int)'3') = 0b00000000000000011111100110000000;
    *(aa+(int)'4') = 0b00000000000000000110001110000000;
    *(aa+(int)'5') = 0b00000000000000011011101110000000;
    *(aa+(int)'6') = 0b00000000000000011011111110000000;
    *(aa+(int)'7') = 0b00000000000000011110001000000000;
    *(aa+(int)'8') = 0b00000000000000011111111110000000;
    *(aa+(int)'9') = 0b00000000000000011111101110000000;
    *(aa+(int)'j') = 0b00000000000000011111111000010011;
    *(aa+(int)'a') = 0b00000000000000000110000000010001;
    *(aa+(int)'b') = 0b00000000000000011101110110000001;
    *(aa+(int)'c') = 0b00000000000000011111100110000001;// '3.'
    *(aa+(int)'d') = 0b00000000000000000110001110000001;
    *(aa+(int)'e') = 0b00000000000000011011101110000001;
    *(aa+(int)'f') = 0b00000000000000011011111110000001;
    *(aa+(int)'g') = 0b00000000000000011110001000000001;
    *(aa+(int)'h') = 0b00000000000000011111111110000001;
    *(aa+(int)'i') = 0b00000000000000011111101110000001;

    *(aa+(int)'z') = 0b00000000000000000001000100000010;
    *(aa+(int)'-') = 0b00000000000000000000000110000000;
    *(aa+(int)'.') = 0b00000000000000010000000000000000;
//    *(aa+(int)'&') = 0b00000000000000010011101110110010;//'&'
//    *(aa+(int)'&') = 0b00000000000000000001010100000101;//'o.'
    *(aa+(int)'&') = 0b00000000000000000011110110000001;//'o.'
    *(aa+(int)'*') = 0b00000000000000000000000111111110;
    *(aa+(int)'\'') = 0b00000000000000000000000000010000;
    *(aa+(int)'%') = 0b00000000000000000000000000000001;
    *(aa+(int)'$') = 0b00000000000000011110011110100000;
    *(aa+(int)'^') = 0b00000000000000000000000000010010;// '/'

    //MSB LSB bit inversion
    uint32_t bb;
    for(int ii=(int)'!';ii<=(int)'z';ii++){
        bb = *(MySegments+ii);
        bb=(bb & 0x0000FFFF)<<16 | (bb & 0xFFFF0000)>>16;
        bb=(bb & 0x00FF00FF)<< 8 | (bb & 0xFF00FF00)>> 8;
        bb=(bb & 0x0F0F0F0F)<< 4 | (bb & 0xF0F0F0F0)>> 4;
        bb=(bb & 0x33333333)<< 2 | (bb & 0xCCCCCCCC)>> 2;
        bb=(bb & 0x55555555)<< 1 | (bb & 0xAAAAAAAA)>> 1;
        bb=bb>>15;
        *(MySegments+ii)=bb;
//        printf("%c ",ii);printb_32(bb);
//        sleep_ms(10);
    }
}

void set_MyNoises(uint32_t* aa){
    *(aa+ 0) = 0b11111111111111111;
    *(aa+ 1) = 0b01111111111111111;
    *(aa+ 2) = 0b10111111111111111;
    *(aa+ 3) = 0b11011111111111111;
    *(aa+ 4) = 0b11101111111111111;
    *(aa+ 5) = 0b11110111111111111;
    *(aa+ 6) = 0b11111011111111111;
    *(aa+ 7) = 0b11111101111111111;
    *(aa+ 8) = 0b11111110111111111;
    *(aa+ 9) = 0b11111111011111111;
    *(aa+10) = 0b11111111101111111;
    *(aa+11) = 0b11111111110111111;
    *(aa+12) = 0b11111111111011111;
    *(aa+13) = 0b11111111111101111;
    *(aa+14) = 0b11111111111110111;
    *(aa+15) = 0b11111111111111011;
    *(aa+16) = 0b11111111111111101;
    *(aa+17) = 0b11111111111111110;
}

void checkMyLines(){
    int na;
    int nb;
    int ii;

    ii=0;
    while(MyLines[ii][0]!=NIL){
        ii++;
    }
    na=ii;
    ii=0;
    while(MyLinesWait[ii]!=NIL){
        ii++;
    }
    nb=ii;
    printf("last MyLines=>%s\n",MyLines[N_LINE-1]);
    printf("last MyLinesWait=>%f2.1\n",MyLinesWait[N_LINE-1]);
    
    if(na!=nb){printf("error! na!=nb na=%3d nb=%3d\n",na,nb);}//while(1){}}
}
void init_gpio() {
    gpio_init(SER);
    gpio_set_dir(SER, GPIO_OUT);
    gpio_set_outover(SER,GPIO_OVERRIDE_NORMAL);
    gpio_init(RCK);
    gpio_set_dir(RCK, GPIO_OUT);
    gpio_set_outover(RCK,GPIO_OVERRIDE_NORMAL);
    gpio_init(SCK);
    gpio_set_dir(SCK, GPIO_OUT);
    gpio_set_outover(SCK,GPIO_OVERRIDE_NORMAL);
    gpio_init(_SCLR);
    gpio_set_dir(_SCLR, GPIO_OUT);
    gpio_set_outover(_SCLR,GPIO_OVERRIDE_NORMAL);
    
}

void sendClear() {
    gpio_put(_SCLR,HIGH);
    gpio_put(SER,LOW);
    gpio_put(SCK,LOW);
    gpio_put(RCK,LOW);
    gpio_put(_SCLR,HIGH);
    sleep_ms(WAIT);
    gpio_put(_SCLR,LOW);
    sleep_ms(WAIT);
    gpio_put(_SCLR,HIGH);
    sleep_ms(WAIT);
//    printf("sendClear\n");
}

void sendRatch() {
    gpio_put(RCK,HIGH);
    sleep_ms(WAIT);
    gpio_put(RCK,LOW);
    sleep_ms(WAIT);
//    printf("sendRatch\n");
}

void pushLow() {
    gpio_put(SER,LOW);
    gpio_put(SCK,HIGH);
    sleep_ms(WAIT);
    gpio_put(SCK,LOW);
    sleep_ms(WAIT);
//    printf("pushLow\n");
}

void pushHigh() {
    gpio_put(SER,HIGH);
    gpio_put(SCK,HIGH);
    sleep_ms(WAIT);
    gpio_put(SCK,LOW);
    sleep_ms(WAIT);
//    printf("pushHigh\n");
}

void printb(unsigned int v) {
//    printf("%u\n",v);
  unsigned int mask = (int)1 << (sizeof(v) * CHAR_BIT - 1);
  do putchar(mask & v ? '1' : '0');
  while (mask >>= 1);
  printf("\n");
}
void printb_32(unsigned int v) {
//    printf("%u\n",v);
  unsigned int mask = (unsigned int)1 << (sizeof(v) * CHAR_BIT - 1) ;
  do putchar(mask & v ? '1' : '0');
  while (mask >>= 1);
  printf("\n");
}
void printb2(unsigned int v,int keta) {
//    printf("%u\n",v);
  unsigned int mask = (int)1 << (keta -1) ;
  do putchar(mask & v ? '1' : '0');
  while (mask >>= 1);
  printf("\n");
}
void printb2_32(uint32_t v,int keta) {
//    printf("%u\n",v);
  uint32_t mask = (uint32_t)1 << (keta - 1) ;
  do putchar(mask & v ? '1' : '0');
  while (mask >>= 1);
  printf("\n");
}

void check_MySegments() {
    for(int ii=(int)'!';ii<=(int)'z';ii++){
        printf("[%c]",ii);
        printb_32(*(MySegments+ii));
    }
}
void check_MyDigits(){
    for(int ii=0;ii<N_KETA;ii++){
        printf("[%2d]",ii);
        printb2(*(MyDigits+ii),N_KETA);
    }
}
void checkPins() {
    printf("SER %s %s\n",gpio_is_dir_out(SER)?"OUT":"IN",gpio_get(SER)?"High":"Low");
    printf("RCK %s %s\n",gpio_is_dir_out(RCK)?"OUT":"IN",gpio_get(RCK)?"High":"Low");
    printf("SCK %s %s\n",gpio_is_dir_out(SCK)?"OUT":"IN",gpio_get(SCK)?"High":"Low");
    printf("_SCLR %s %s\n",gpio_is_dir_out(_SCLR)?"OUT":"IN",gpio_get(_SCLR)?"High":"Low");
}

void pushHL_MyDigits(uint32_t v,int keta_to_send) {
  uint32_t mask = (int)1 << (keta_to_send - 1);
  do {
    if(mask & v) {
        pushHigh();
    }else{
        pushLow();
    }
  } while (mask >>= 1);
}
void pushHL_MySegments(uint32_t v,int ketaToMakeNoise) {

   //noise wo mazeru
    uint32_t noise = 0b11111111111111111;//N_SEGMENT no kzudake 1 wo narabetekudasai
 
//    for(int ii=0;ii<MyNoiseKeta[ketaToMakeNoise];ii++){
    for(int ii=0;ii<10;ii++){
        int rnd = (int) (round((float)get_rand_32()/(float)0xFFFFFFFF*(float)N_NOISE));
        noise = noise & MyNoises[rnd];
    }

    v = v & noise;    
    uint32_t mask = (int)1 << (N_SEGMENT - 1);
    do {
        if(mask & v) {
            pushHigh();
        }else{
            pushLow();
        }
    } while (mask >>= 1);
}
void pushChar(char cc,int keta) {
    pushHL_MySegments(MySegments[(int)cc],keta);
    pushHL_MyDigits(MyDigits[keta],N_KETA);//65535
    sendRatch();
    //sleep_ms(0.0001);
    sendClear();
}
void sendLine(char* aa){
    int debug = false;
    if(debug)printf("[");
    for(int ii=0;ii<N_KETA;ii++){
        pushChar(*(aa+ii),ii);
        if(debug)printf("%c",*(aa+ii));
    }
    if(debug)printf("] sendLine\n");
}

void mojiretsuCopy(char *aa,char *bb){
//[0]-[nn-1]
    int nb=-1;
    for(int ii=0;ii<N_KETA_NIL;ii++)if(*(bb+ii)==NIL){nb = ii;break;}
    if(nb==-1){printf("error nb==-1");while(1){}}
    for(int ii=0;ii<nb;ii++)*(aa+ii) = *(bb+ii);
    for(int ii=nb;ii<N_KETA_NIL;ii++)*(aa+ii)=NIL;
//    printCharVariable("mojiretsuCopy bb",bb);
//    printCharVariable("mojiretsuCopy aa",aa);
}
void mojiretsuConcate(char *aa,char *bb){
    int na=-1;//moji no kazu
    for(int ii=0;ii<N_KETA_NIL;ii++)if(*(aa+ii)==NIL){na = ii;break;}
    if(na==-1){printf("error in mojiretsuConcate na=-1");while(1){}}

    int nb=-1;//moji no kazu
    for(int ii=0;ii<N_KETA_NIL;ii++)if(*(bb+ii)==NIL){nb = ii;break;}
    if(nb==-1){printf("error in mojiretsuConcate nb=-1");while(1){}}

    if((na+nb)>N_KETA_NIL){printf("error na+nb > N_KETA\n");while(1){}}

    for(int ii=0;ii<nb;ii++)*(aa+na+ii)=*(bb+ii);
    for(int ii=0;(na+nb+ii+1)<N_KETA_NIL;ii++)*(aa+na+nb+ii)=NIL;
}
void mojiretsuConcateChar(char *aa,char cc){
    int na=-1;//moji no kazu
    for(int ii=0;ii<N_KETA_NIL;ii++)if(*(aa+ii)==NIL){na = ii;break;}
    if(na==-1){printf("error na==-1\n");while(1){}}
    *(aa+na)=cc;
    for(int ii=0;(ii+na+1)<N_KETA_NIL;ii++)*(aa+na+1+ii)=NIL;
//    for(int ii=0;ii<N_KETA;ii++){printf("%2d_",aa[ii]);}
//    putchar('\n');
}
void mojiretsuConcateKuuhaku(char *aa,int nKuuhaku){
    int na=-1;
    for(int ii=0;ii<N_KETA_NIL;ii++)if(*(aa+ii)==NIL){ na = ii;break;}
    if(na==-1){*(aa+0)=NIL;na=0;}
    if((na+nKuuhaku)>N_KETA_NIL){
        printf("error na+nKuuhaku > N_KETA\n");
        printf("na=%d nb=%d\n",na,nKuuhaku);
        printCharVariable("aa",aa);
        while(1){}
    }
    for(int ii=0;ii<nKuuhaku;ii++)*(aa+na+ii)=' ';
    for(int ii=nKuuhaku;(ii+na)<N_KETA_NIL;ii++)*(aa+na+ii)=NIL;
}
int mojiretsuLength(char *aa){
    int na=-1;
    for(int ii=0;ii<N_KETA_NIL;ii++)if(*(aa+ii)==NIL){na = ii;break;}
    if(na==-1){printf("error na=-1 in mojiretsuLength\n"); while(1){}}

    return na;
}

void printCharVariable(char index[],char* aa){
    printf("%s %x ",index,aa);
    for(int ii=0;ii<N_KETA_NIL;ii++)printf("%2d_",(int)*(aa+ii));
    putchar('[');
    for(int ii=0;ii<N_KETA;ii++)printf("%c",*(aa+ii));
    putchar(']');
    putchar('\n');
}

bool timer_callback(){
    timeup_bool = true;
    return(false);
}
void displayLineOkkake(char* aLine,int iWait,repeating_timer_t *timer){
// aLine : mojiretsu
// iWait : hyoujijikan
        
    char* aCTD = (char*)malloc(N_KETA_NIL*sizeof(char));////////////////look out//////////////////
    *(aCTD+0) = NIL;
    char* aKotei = (char*)malloc(N_KETA_NIL*sizeof(char));;////////////////look out//////////////////
    *(aKotei+0) = NIL;
    char cMove = aLine[0];
    int nKotei = 0;
    for(int k=0;k<N_KETA;k++){
        cMove = *(aLine+k);
        if(cMove != ' '){
            mojiretsuCopy(aCTD,aKotei);
            for(int i=0;i<(N_KETA-nKotei);i++){
                //Sakino Kuuhaku
                mojiretsuConcateKuuhaku(aCTD,16 - nKotei - i -1);

                mojiretsuConcateChar(aCTD,cMove);
                //cMove No Atono Kuuhaku
                mojiretsuConcateKuuhaku(aCTD,i+1);// += KUUHAKU[0:i]
                //printf("%s\n",aCTD);
                timeup_bool=false;
                add_repeating_timer_ms(WAIT_IDO_MS,&timer_callback,NULL,timer);
                while(1){
                    sendLine(aCTD);//-(WAIT_IDO_MS(msec) keika surumade onaji hyoujiwo tuzukeru
                    if(timeup_bool)break;
                }


                mojiretsuCopy(aCTD,aKotei);

            }
        }


                
        mojiretsuConcateChar(aKotei,cMove);
        nKotei++;
    }


    timeup_bool = false;
    add_repeating_timer_ms(-1000*iWait,&timer_callback,NULL,timer);
    while(1){
        sendLine(aLine);//1000+iWait(msec) keika surumade onaji hyoujiwo tuzukeru
        if(timeup_bool)break;
    }
    cancel_repeating_timer(timer);



    //N_KETA no mojiwo 1tuzutu ugokasuyo
    for(int k=0;k<N_KETA;k++){

        cMove = aLine[k];
        *(aCTD+0) = NIL;
        if(cMove != ' '){
            //######## [aKotei]noSeisei #########
            mojiretsuCopy(aKotei,aLine+sizeof(char)*(k+1));//sKotei = aLine[k+1:16]
            nKotei = mojiretsuLength(aKotei);
            //printCharVariable("aKotei",aKotei);

            //cMove wo ugokasu kaisuu => N_KETA-nKotei
            for(int i=0;i<(N_KETA-nKotei);i++){
                mojiretsuConcateKuuhaku(aCTD,N_KETA-nKotei-1-i);
                mojiretsuConcateChar(aCTD,cMove);
                mojiretsuConcateKuuhaku(aCTD,i);
                mojiretsuConcate(aCTD,aKotei);
                timeup_bool=false;
                add_repeating_timer_ms(WAIT_IDO_MS,&timer_callback,NULL,timer);
                while(1){
                    sendLine(aCTD);//-WAIT_IDO_MS(msec)keika surumade onaji hyoujiwo tuzukeru
                    if(timeup_bool)break;
                }
                aCTD[0] = NIL;
            }
        }
    }

        //次の表示までのインターバルをここに書いてもいいね
//        sCTD = "        "
//        start = time.time()
//        while time.time() - start < 0.005:
//            sendChars(sCTD)
}

int main() {
    static repeating_timer_t timer;

    stdio_init_all();

    printf("hello start\n");
    checkMyLines();


    //segments
    MySegments = (uint32_t*)malloc(0xFF * sizeof(uint32_t));
    set_MySegments(MySegments);


    //keta
    MyDigits = (uint32_t*)malloc(N_KETA * sizeof(uint32_t));
    set_MyDigits(MyDigits);

    //noise
    MyNoises = (uint32_t*)malloc(N_NOISE * sizeof(uint32_t));
    set_MyNoises(MyNoises);

    /*
    checkPins();
    check_MySegments();
    check_MyDigits();
    sleep_ms(1);while(1){}
    */



    init_gpio();
    sendClear();
    sendRatch();
    //sleep_ms(3);//この間にLEDを消して
    while(1){
        for(int nLine=0;nLine<N_LINE;nLine++){
            displayLineOkkake(MyLines[nLine],MyLinesWait[nLine],&timer);
        }
    }
 
    
}
