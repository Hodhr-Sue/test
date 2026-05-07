#pragma once
#ifndef __COLOR_H__
#define __COLOR_H__

/* ==================== 颜色输出总开关 ==================== */
/*
 * @brief 彩色终端输出
 * @author Qwen wukangning
 * @date 2026/4/18
 * 
 * @details 使用时添加到串口的头文件里
 *     eg:  前景：\x1B[38;5;<编号>m
 *          背景：\x1B[48;5;<编号>m
 * 
 * @marco USE_COLOR_OUTPUT 关闭时所有宏为空，无 ANSI 序列。
 */

#define USE_COLOR_OUTPUT 1
#if USE_COLOR_OUTPUT

/* ---------- 前景色（文字颜色）---------- */
#define BLACK   "\x1B[30m"
#define RED     "\x1B[31m"
#define GREEN   "\x1B[32m"
#define YELLOW  "\x1B[33m"
#define BLUE    "\x1B[34m"
#define MAGENTA "\x1B[35m"
#define CYAN    "\x1B[36m"
#define WHITE   "\x1B[37m"

/* ---------- 背景色 ---------- */
#define BG_BLACK   "\x1B[40m"
#define BG_RED     "\x1B[41m"
#define BG_GREEN   "\x1B[42m"
#define BG_YELLOW  "\x1B[43m"
#define BG_BLUE    "\x1B[44m"
#define BG_MAGENTA "\x1B[45m"
#define BG_CYAN    "\x1B[46m"
#define BG_WHITE   "\x1B[47m"

/* ---------- 文字样式（注意：终端支持程度不同）---------- */
#define BOLD      "\x1B[1m"      // 加粗
#define DIM       "\x1B[2m"      // 暗淡
#define ITALIC    "\x1B[3m"      // 斜体；（ Windows不支持 ）
#define UNDERLINE "\x1B[4m"      // 下划线；
#define BLINK     "\x1B[5m"      // 闪烁；（ Windows不支持 ）
#define REVERSE   "\x1B[7m"      // 反色：前景与背景互换
#define HIDDEN    "\x1B[8m"      // 隐藏文字（不可见）；

/* ---------- 重置所有样式 ---------- */
#define RESET     "\x1B[0m"

/* ---------- 常用组合（加粗+颜色）---------- */ 
#define BOLD_RED     "\x1B[1;31m"
#define BOLD_GREEN   "\x1B[1;32m"
#define BOLD_YELLOW  "\x1B[1;33m"
#define BOLD_BLUE    "\x1B[1;34m"

#else

/* ---------- 关闭颜色：所有宏为空字符串 ---------- */
#define BLACK   ""
#define RED     ""
#define GREEN   ""
#define YELLOW  ""
#define BLUE    ""
#define MAGENTA ""
#define CYAN    ""
#define WHITE   ""

#define BG_BLACK   ""
#define BG_RED     ""
#define BG_GREEN   ""
#define BG_YELLOW  ""
#define BG_BLUE    ""
#define BG_MAGENTA ""
#define BG_CYAN    ""
#define BG_WHITE   ""

#define BOLD      ""
#define DIM       ""
#define ITALIC    ""
#define UNDERLINE ""
#define BLINK     ""
#define REVERSE   ""
#define HIDDEN    ""

#define RESET     ""

#define BOLD_RED     ""
#define BOLD_GREEN   ""
#define BOLD_YELLOW  ""
#define BOLD_BLUE    ""

#endif /* USE_COLOR_OUTPUT */

#endif /* __COLOR_H__ */