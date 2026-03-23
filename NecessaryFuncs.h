#ifndef NECESSARYFUNCS_H
#define NECESSARYFUNCS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>


enum JOB {teacher = 1, labman, adminstrative_staff, T_and_L, A_and_T};

typedef struct chain_node{
	char* name;    
	int salary;    
	int job_ind;
	int ID;   
	struct chain_node* next;  
	struct chain_node* parent;
} chain_node;

// 单一链表声明
extern chain_node* data;

int query_next_act();
chain_node* find(chain_node* data, int ID);
void display_info(chain_node* data);
void insert(chain_node** head, chain_node* target);
int Compute(chain_node** new_node);
void add();
void remove_node(chain_node** head, int ID);
void modify(chain_node** head, int ID);
void load_data();
void save_data();

#endif