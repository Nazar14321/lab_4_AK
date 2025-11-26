#ifndef HELLO1_H
#define HELLO1_H

#include <linux/list.h>
#include <linux/ktime.h>


struct hello_event {
	struct list_head list;
	ktime_t t_before;
	ktime_t t_after;
};


int print_hello(unsigned int count);

#endif 
