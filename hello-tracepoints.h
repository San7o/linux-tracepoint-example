// SPDX-License-Identifier: GPL-2.0-only OR MIT
// Author:  Giovanni Santini
// Mail:    giovanni.santini@proton.me
// Github:  @San7o

#undef TRACE_SYSTEM
#define TRACE_SYSTEM hello

#if !defined(_HELLO_TRACE_H) || defined(TRACE_HEADER_MULTI_READ)
#define _HELLO_TRACE_H

#include <linux/tracepoint.h>

TRACE_EVENT(hello,
            
            TP_PROTO(unsigned long time, unsigned long count),
            
            TP_ARGS(time, count),
            
            TP_STRUCT__entry(
                             __field(      unsigned long, time   )
                             __field(      unsigned long, count  )
            ),

            TP_fast_assign(
                           __entry->time = jiffies;
                           __entry->count = count;
            ),

            TP_printk("time=%lu count=%lu", __entry->time, __entry->count)
);

#endif /* _HELLO_TRACE_H */

/* This part must be outside protection */
#undef TRACE_INCLUDE_PATH
#define TRACE_INCLUDE_PATH .
#define TRACE_INCLUDE_FILE hello-tracepoints
#include <trace/define_trace.h>
