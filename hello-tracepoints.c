// SPDX-License-Identifier: GPL-2.0-only OR MIT
// Author:  Giovanni Santini
// Mail:    giovanni.santini@proton.me
// Github:  @San7o

#include <linux/module.h>
#include <linux/kthread.h>

#define CREATE_TRACE_POINTS
#include "hello-tracepoints.h"

static void hello_tracepoints_thread_func(void)
{
  static unsigned long count;

  set_current_state(TASK_INTERRUPTIBLE);
  schedule_timeout(HZ);
  printk("hello tracepoints! %lu\n", count);
  /* jiffies counts the time intervals between system timer
     interrupts. It is used to measure elapsed time in seconds by
     dividing it by the HZ constant */
  trace_hello(jiffies, count);
  count++;
}

static int hello_tracepoints_thread(void *arg)
{
  while (!kthread_should_stop())
    hello_tracepoints_thread_func();

  return 0;
}

static struct task_struct *hello_tracepoints_tsk;

static int __init hello_tracepoints_init(void)
{
  hello_tracepoints_tsk = kthread_run(hello_tracepoints_thread, NULL, "hello-tracepoints-thread");
  if (IS_ERR(hello_tracepoints_tsk))
    return -1;

  /* Write something to the ringbuffer directly */
  trace_printk("Hello, ftrace!");
  
  return 0;
}

static void __exit hello_tracepoints_cleanup(void)
{
  kthread_stop(hello_tracepoints_tsk);
}

module_init(hello_tracepoints_init);
module_exit(hello_tracepoints_cleanup);

MODULE_AUTHOR("Giovanni Santini");
MODULE_DESCRIPTION("tracepoints example");
MODULE_LICENSE("Dual MIT/GPL");
