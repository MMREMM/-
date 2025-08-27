#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_STUDENTS 1000

//以下为函数原型声明 
void add();
void del();
void search();
void change();
void save();
void load();
void all();
int findbyid(int id);
int findbyname(char name);

//定义结构体以储存学号、姓名、成绩 
typedef struct{
	int id;
	char name[50];
	float score;
} Student;

//定义全局变量 
Student students[MAX_STUDENTS];
int count=0;

//主函数 (菜单界面)
int main(){
	int choice;
	load();
	do{
		printf("\n===== 成绩管理系统 =====\n");
		printf("输入1 => 添加学生成绩\n");
		printf("输入2 => 删除学生成绩\n");
		printf("输入3 => 查询学生成绩\n");
		printf("输入4 => 修改学生成绩\n");
		printf("输入5 => 显示所有成绩\n");
		printf("输入6 => 保存数据至文件\n");
		printf("输入0 => 退出系统\n");
		printf("请选择操作：");
		scanf("%d",&choice);
		switch(choice){
			case 1:add();break;
			case 2:del();break;
			case 3:search();break;
			case 4:change();break;
			case 5:all();break;
			case 6:save();break;
			case 0:
				save();
				printf("谢谢使用！\n");
				break;
			default:printf("无效选择！\n");
		}
	}while(choice!=0);
	
	return 0;
}

//添加成绩 
void add(){
	if(count>=MAX_STUDENTS){
		printf("当前学生数量已达上限，无法添加！\n");
		return;
	}
	printf("请输入学号：");
	scanf("%d",&students[count].id);
	for(int i=0;i<count;i++){
		if(students[i].id==students[count].id){
			printf("当前学号已存在！\n");
			return;
		}
	}
	printf("请输入姓名：");
	scanf("%s",&students[count].name);
	printf("请输入成绩：");
	scanf("%f",&students[count].score);
	count++;
	printf("添加成功！\n");
}

//删除成绩
void del(){
	int id,a=-1;
	printf("请输入要删除的学生学号："); 
	scanf("%d",&id);
	for(int i=0;i<count;i++){
		if(students[i].id==id){
			a=i;
			break;
		}
	} 
	if(a==-1){
		printf("未找到该学生！\n");
		return;
	}
	for(int i=a;i<count-1;i++){
		students[i]=students[i+1];
	}
	count--;
	printf("删除成功！\n");
} 

//查询成绩
void search(){
	int choice,id;
	printf("请选择查询方式：\n");
	printf("输入1 => 按学号查询\n");
	printf("输入2 => 按姓名查询\n");
	printf("请选择：");
	scanf("%d",&choice);
	if(choice==1){
		printf("请输入要查询的学号：");
		scanf("%d",&id);
		for(int i=0;i<count;i++){
			if(students[i].id==id){
				printf("学号：%d——姓名：%s——成绩：%.2f\n",students[i].id,students[i].name,students[i].score);
				return;
			}
		}
		printf("未找到该学生！\n");
	}else if(choice==2){
		char name[50];
		printf("请输入要查询的姓名：");
		scanf("%s", name);
		int found=0;
		for(int i=0;i<count;i++){
			if(strcmp(students[i].name,name)==0){
				printf("学号：%d——姓名：%s——成绩：%.2f\n",students[i].id,students[i].name,students[i].score);
				found=1;
			}
		}
		if(found==0) printf("未找到该学生！\n");
	}else{
		printf("无效选择！\n");
	}
} 

//修改成绩
void change(){
	int id,a=-1;
	printf("请输入要修改的学生学号："); 
	scanf("%d",&id);
	for(int i=0;i<count;i++){
		if(students[i].id==id){
			a=i;
			break;
		}
	} 
	if(a==-1){
		printf("未找到该学生！\n");
		return;
	}
	printf("当前信息：\n学号：%d——姓名：%s——成绩：%.2f/n",students[a].id,students[a].name,students[a].score);
	printf("输入新的成绩（若不需要修改请输入-1）");
	float newscore;
	scanf("%f",&newscore);
	if(newscore>=0){
		students[a].score=newscore;
	}
	printf("修改成功！\n");
} 

//显示成绩
void all(){
	if(count==0){
		printf("当前没有成绩记录！\n");
		return;
	}
	printf("学号\t姓名\t成绩\n");
	printf("——————————————————\n");
	for(int i=0;i<count;i++){
		printf("%d\t%s\t%.2f\n",students[i].id,students[i].name,students[i].score);
	}
} 

//文件操作
void save(){
	FILE *file=fopen("students.dat","wb");
	if(file==NULL){
		printf("无法打开文件进行保存！\n");
		return;
	}
	fwrite(&count,sizeof(int), 1,file);
	fwrite(students,sizeof(Student),count,file);
	fclose(file);
	printf("数据已保存到文件！\n");
} 
void load(){
	FILE *file=fopen("students.dat","rb");
	if(file==NULL){
		printf("无法找到数据文件！将创建新文件。\n");
		return;
	}
	fread(&count,sizeof(int),1,file);
	fread(students,sizeof(Student),count,file);
	fclose(file);
	printf("数据已从文件加载！\n");
}
