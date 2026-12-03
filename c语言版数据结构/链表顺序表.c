#include <stdio.h>
#include <stdlib.h>
typedef struct Lnode{
	struct Lnode *next;
	int data;
}Lnode;
Lnode * init_node(){
	Lnode *new_node=(Lnode*)malloc(sizeof(Lnode));
	if(new_node==NULL) exit(1);
	new_node->next=NULL;
	new_node->data=0;
	return new_node;
}
void insert_head(Lnode *head,int x){
	Lnode *new_node=(Lnode*)malloc(sizeof(Lnode));
	if(new_node==NULL) exit(1);
	new_node->next=head->next;
	head->next=new_node;
	new_node->data=x;
}
void insert_tail(Lnode *head,int x){
	Lnode *new_node=(Lnode*)malloc(sizeof(Lnode));
	new_node->next=NULL;
	if(new_node==NULL) exit(1);
	Lnode *p=head;
	while(p!=NULL&&p->next!=NULL){
		p=p->next;
	}
	p->next=new_node;
	new_node->data=x;
}
void insert_mid(Lnode *head,int x,int order){
	Lnode *new_node=(Lnode*)malloc(sizeof(Lnode));
	new_node->next=NULL;
	if(new_node==NULL) exit(1);
	new_node->data=x;
	Lnode *p=head;
	for(int i=0;i<order-1;i++){
	if(p->next==NULL) break;
	p=p->next;
	}
	new_node->next=p->next;
	p->next=new_node;
}
void de_node(Lnode* head,int order){
	int i;
	Lnode *p=head;
	if(p->next==NULL){
	printf("只有头节点");
	return;
	}
	for(i=0;i<order-1;i++){
	if(p->next->next==NULL) break;
	p=p->next;
	}
	if(i<order-1){
		printf("超出链表");
		return;
	}else{
	Lnode *temp=p->next;
	p->next=p->next->next;
	free(temp);
	}
	
}
void print_list(Lnode *head){
	Lnode *p=head->next;
	printf("链表：");
	while(p!=NULL){
		printf("%d ",p->data);
		p=p->next;
	}
	printf("\n");
}

int main(){
	Lnode *head=init_node();
	
	printf("=== 测试头插 ===\n");
	insert_head(head,1);
	insert_head(head,2);
	insert_head(head,3);
	print_list(head);          // 期望：3 2 1
	
	printf("\n=== 测试尾插 ===\n");
	insert_tail(head,4);
	insert_tail(head,5);
	print_list(head);          // 期望：3 2 1 4 5
	
	printf("\n=== 测试中间插入 ===\n");
	insert_mid(head,99,2);     // 在第2个位置插入99
	print_list(head);          // 期望：3 99 2 1 4 5
	
	insert_mid(head,88,1);     // 在第1个位置插入
	print_list(head);          // 期望：3 88 99 2 1 4 5
	
	printf("\n=== 测试插入位置超限 ===\n");
	insert_mid(head,77,100);   // 超限，应该尾插
	print_list(head);
	
	printf("\n=== 测试删除 ===\n");
	de_node(head,3);           // 删第3个
	print_list(head);
	
	de_node(head,1);           // 删第1个
	print_list(head);
	
	printf("\n=== 测试删除超限 ===\n");
	de_node(head,100);         // 应该打印"超出链表"
	print_list(head);          // 链表不变
	
	printf("\n=== 测试删除最后一个 ===\n");
	while(head->next!=NULL){
		de_node(head,1);
		print_list(head);
	}
	printf("链表已空\n");
	
	printf("\n=== 测试空链表删除 ===\n");
	de_node(head,1);           // 应该打印"只有头节点"
	
	return 0;
}


