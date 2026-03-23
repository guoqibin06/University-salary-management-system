#include "NecessaryFuncs.h"

// 工作类型
enum JOB job;
char name[30];       // 30个字符以内员工姓名 
int workload;        // 实际工作量
int ID;				 //员工号必须是数字
int base_salary;     // 基本工资
int lession_fee;     // 课时费
const int lab_allowance = 150;        // 实验室补助
const int adminstrative_allowance = 250; // 行政补贴
int job_ind;         // 岗位索引，对应枚举类型的下标


chain_node* data = NULL;

// 界面交互函数
int query_next_act(){
	int choice = 0;
	while(1){
		printf("\n=============================================\n");
		printf("欢迎使用高校薪资管理系统\n");
		printf("请选择您的操作，按对应数字键：\n");
		printf("1、新增\n2、删除\n3、修改\n4、查询\n5、退出\n");
		printf("=============================================\n");
		scanf("%d", &choice);
		if(choice < 1 || choice > 5){
			printf("无效输入，请重新输入！\n");
		}else{
			return choice;
		}
	}
} 

chain_node* find(chain_node* data, int ID){
	while(data != NULL){
		if(data->ID == ID){
			return data; 
		}
		data = data->next;
	}
	printf("查无此人！\n");
	return NULL;
}

void display_info(chain_node* data){
	printf("姓名\t工号\t工资\t岗位\n");
	chain_node* temp = data;
	// 遍历打印所有员工
	while(temp != NULL){
		printf("%s\t%d\t%d\t%d\n",temp->name,temp->ID,temp->salary,temp->job_ind);
		temp = temp->next;
	}

	//数据量多时查询指定的人
	printf("\n请输入想要查询的员工ID：");
	scanf("%d", &ID);
	chain_node* target_node = find(data, ID);
	if(!target_node){
		printf("无效ID！\n");
		return;
	}
	// 打印员工信息
    printf("\n姓名：%s\n", target_node->name);
    printf("工号：%d\n", target_node->ID);
    printf("薪资：%d\n", target_node->salary);
    job = target_node->job_ind;
    // 根据岗位索引匹配岗位名称并打印
    switch(job){
    	case teacher:
    		printf("岗位：教师\n");
    		break;
    	case labman:
    		printf("岗位：实验员\n");
    		break;
    	case adminstrative_staff:
    		printf("岗位：行政人员\n");
    		break;
    	case T_and_L:
    		printf("岗位：教师兼实验员\n");
    		break;
    	case A_and_T:
    		printf("岗位：行政人员兼教师\n");
    		break;
    	default:
    		printf("无效岗位\n");
	}
} 

void insert(chain_node** head, chain_node* target){
	if(*head != NULL){
		target->next = *head;
		target->parent = NULL;
		(*head)->parent = target;
	}
	*head = target;
}

// 薪资计算（完全不变）
int Compute(chain_node** new_node){
	int base_workload;
	switch (job){
		// 教师：基本工资 + 课时费
		case teacher:
			base_salary = 800;
			base_workload = 120; 
			lession_fee = (workload - base_workload) * 20;
			(*new_node)->salary = lession_fee + base_salary;
			break;
		// 实验员：基本工资 + 实验室补助
		case labman:
			base_salary = 650;
			base_workload = 70; 
			(*new_node)->salary = base_salary + lab_allowance;
			break;
		// 行政人员：基本工资 + 行政补贴
		case adminstrative_staff:
			base_salary = 750;
			(*new_node)->salary = base_salary + adminstrative_allowance;
			break;
		// 教师兼实验员：教师薪资 + 实验室补助
		case T_and_L:
			base_salary = 800;
			base_workload = 120; 
			lession_fee = (workload - base_workload) * 20;
			(*new_node)->salary = lession_fee + base_salary + lab_allowance;
			break;		
		// 行政兼教师：教师薪资 + 行政补贴
		case A_and_T:
			base_salary = 800;
			base_workload = 120; 
			lession_fee = (workload - base_workload) * 20;
			(*new_node)->salary = lession_fee + base_salary + adminstrative_allowance;
			break;	
		default:
			printf("无效岗位！\n"); 
			return 0;
	}
	return (*new_node)->salary;
}

void add(){
	printf("\n请输入员工姓名：");
	scanf("%s", name);
	printf("输入你的工号（数字）: ");
	scanf("%d", &ID);
	//如果存在则退出
	if(find(data,ID)){
		printf("员工信息已存在，添加失败");
		return;
	}
	printf("输入你上学期的工作量：");
	scanf("%d", &workload);
	// 输入检验
	while(workload < 0 || workload > 1000){
		printf("工作量不合法！请重新输入（0 < 工作量 ≤ 1000）：");
		scanf("%d", &workload);
	}
	printf("请选择员工的岗位，按对应数字键：\n");
	printf("1、教师\n2、实验员\n3、行政人员\n4、教师兼实验员\n5、行政人员兼教师\n");
	scanf("%d", &job_ind); 
	job = job_ind;

	// 分配节点内存
	chain_node* new_node = (chain_node*)malloc(sizeof(chain_node));
	new_node->name = (char*)malloc(30 * sizeof(char));
	strcpy(new_node->name, name);
	new_node->job_ind = job_ind;
	new_node->ID = ID;
	new_node->next = NULL;
	new_node->parent = NULL;
	// 计算薪资
	Compute(&new_node);
	insert(&data, new_node);
	printf("信息录入成功！\n");
}

void remove_node(chain_node** head, int ID){
	chain_node* target_node = find(*head, ID);
	if(target_node == NULL) return;

	// 处理头节点情况
	if(target_node->parent == NULL){
		*head = target_node->next;
	}
	// 连接前后节点
	if(target_node->next != NULL){
		target_node->next->parent = target_node->parent;
	}
	if(target_node->parent != NULL){
		target_node->parent->next = target_node->next;
	}
	// 释放内存
	free(target_node->name);
	free(target_node);
	printf("删除成功！\n");
} 

void modify(chain_node** head, int ID){
	chain_node* target_node = find(*head, ID);
	if(target_node == NULL) return;

	printf("\n请输入员工姓名：");
	scanf("%s", name);
	printf("输入你上学期的工作量：");
	scanf("%d", &workload);
	// 输入合法性校验
	while(workload < 0 || workload > 1000){
		printf("工作量不合法！请重新输入（0 < 工作量 ≤ 1000）：");
		scanf("%d", &workload);
	}
	printf("请选择员工的岗位，按对应数字键：\n");
	printf("1、教师\n2、实验员\n3、行政人员\n4、教师兼实验员\n5、行政人员兼教师\n");
	scanf("%d", &job_ind); 
	job = job_ind;

	free(target_node->name);
	target_node->name = (char*)malloc(30 * sizeof(char));
	strcpy(target_node->name, name);
	target_node->job_ind = job_ind;
	// 重新计算薪资
	Compute(&target_node);
	printf("修改成功！\n");
}

void load_data(){
    FILE* fp = fopen("data.txt", "r");
    if(fp == NULL){
        printf("无历史数据\n");
        return;
    }
    char name_tmp[30];
    int sal, job, id;
    while(fscanf(fp, "%s %d %d %d", name_tmp, &sal, &job, &id) == 4){
        chain_node* node = (chain_node*)malloc(sizeof(chain_node));
        node->name = (char*)malloc(30);
        strcpy(node->name, name_tmp);
        node->salary = sal;
        node->job_ind = job;
        node->ID = id;
        node->next = NULL;
        node->parent = NULL;
        insert(&data, node);
    }
    fclose(fp);
    printf("历史数据加载成功！\n");
}

void save_data(){
    FILE* fp = fopen("data.txt", "w");
    if(fp == NULL){
        printf("文件保存失败！\n");
        return;
    }
    chain_node* tmp = data;
    while(tmp != NULL){
        fprintf(fp, "%s %d %d %d\n", tmp->name, tmp->salary, tmp->job_ind, tmp->ID);
        tmp = tmp->next;
    }
    fclose(fp);
    printf("所有数据已保存到文件！\n");
}

//问题：员工号必须是数字