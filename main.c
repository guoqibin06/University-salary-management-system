#include "NecessaryFuncs.h"

int main(){
	// 初始化单一链表
	data = NULL; 

	load_data();

	while(1){
		int choice = query_next_act();
		int ID;
		switch(choice){
			case 1:
				add();
				break;
			case 2:
				printf("请输入要删除的员工ID：");
				scanf("%d", &ID); 			
				remove_node(&data, ID);
				break;
			case 3:
				printf("请输入要修改的员工ID：");
				scanf("%d", &ID); 		
				modify(&data, ID);
				break;
			case 4:
				display_info(data);
				break;
			case 5:
				save_data();
				printf("退出系统！\n");
				return 0;
			default:
				printf("无效输入！\n");
		}
	}
	return 0;
}