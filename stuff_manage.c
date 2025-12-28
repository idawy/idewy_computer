#include<stdio.h>
#include<stdlib.h>
#include<string.h>
//定义员工信息结构体 
typedef struct
{
	char name[20];
	char sex[5];
	int salary;
	char position[10];
	char telephone[40];
	char home[40];
	
}basic;
//声明函数，防止隐式定义警告 
//菜单函数声明 
void menu_bar(basic *stu_ptr);
//查找函数（2个）声明与定义 
void search_open(FILE *fps,basic *stu_ptr);
void type_search(basic *stu_ptr)
{
	//定义文件指针与变量名 
	FILE *fp;
	char filename[3][40]={"day_manage","night_manage","four_manage"};
	char input_time[20];
	int in_put=0;
	printf("请输入您要查看的班次（1=白天班/2=夜班/3=四点班）：\n");
	start:
	//获取用户输入 
	scanf("%d",&in_put);
	int c;
	while((c=getchar())!='\n'&&c!=EOF); 
	//根据用户输入打开对应的文件 
	if(in_put==1)
	{
		fp=fopen(filename[0],"r");
		if(fp==NULL){
			printf("Can't open %s",filename[0]);
			return;
		}
		//调用子函数 
		search_open(fp,stu_ptr);
	}
	else if(in_put==2)
	{
		fp=fopen(filename[1],"r");
		if(fp==NULL){
			printf("Can't open %s",filename[1]);
			return;
		}
		search_open(fp,stu_ptr);
	}
	else if(in_put==3)
	{
		fp=fopen(filename[2],"r");
		if(fp==NULL){
			printf("Can't open %s",filename[2]);
			return;
		}
		search_open(fp,stu_ptr);
	}
	else{
		//利用goto跳转语句处理输入异常，提高用户体验 
		printf("输入无效，请输入正确的班次（1=白天班/2=夜班/3=四点班）！\n");
		goto start;
	}
}
//查找功能的子函数 
void search_open(FILE *fps,basic *stu_ptr)
{
	//判断传递的形参是否正确 
		if(fps==NULL||stu_ptr==NULL)
	{
		printf("错误！文件指针或结构体指针无效\n");
		return;
	}
	rewind(fps);
	//输出表头 
	printf("人员信息如下：\n");
    printf("%-8s%-4s%-8s%-12s%-12s%-15s\n","姓名", "性别", "工资", "职位", "电话", "住址");
    //循环读取和输出 
	while((fscanf(fps,"%s%s%d%s%s%s",       //从文件中读取员工信息 
	stu_ptr->name,
	stu_ptr->sex,
	&(stu_ptr->salary),
	stu_ptr->position,
	stu_ptr->telephone,
	stu_ptr->home 
	))==6){
		//输出员工信息 
		printf("%-8s%-4s%-8d%-10s%-12s%-15s\n",
	    stu_ptr->name,
	    stu_ptr->sex,
	    stu_ptr->salary,
	    stu_ptr->position,
	    stu_ptr->telephone,
	    stu_ptr->home
	    );
	}
	//判断指针是否到文件结尾 
	if(feof(fps))
	{
		printf("所有员工信息读取完毕！\n");
	}else{
		printf("出错！\n");
	}
	//关闭指针，并使其为空指针 
	fclose(fps); 
	fps=NULL;
	//调用菜单函数 
	menu_bar(stu_ptr);
}
//添加功能的主函数与子函数 
void add_open(FILE *fpd,basic *stu_ptr);
void type_add(basic *stu_ptr)
{
	//定义文件指针和文件名 
	FILE *fp;
	char filename[3][40]={"day_manage","night_manage","four_manage"};
	char input_time[20];
	int in_put=0;
	printf("请输入您要查看的班次（1=白天班/2=夜班/3=四点班）：\n");
	error_again:
	//获取用户输入,同时清除缓冲区 
	scanf("%d",&in_put);
	int c;
	while((c=getchar())!='\n'&&c!=EOF);  
	//根据用户输入调用合适的子函数 
	if(in_put==1)
	{
		//打开文件 
		fp=fopen(filename[0],"a");
		if(fp==NULL){
			printf("Can't open %s",filename[0]);
			return;
		}
		//调用子函数 
		add_open(fp,stu_ptr);
		//关闭指针 
		fclose(fp);
		fp=NULL;
	}
	else if(in_put==2)
	{
		//打开文件 
		fp=fopen(filename[1],"a");
		if(fp==NULL){
			printf("Can't open %s",filename[1]);
			return;
		}
		//调用子函数 
		add_open(fp,stu_ptr);
		//关闭指针 
		fclose(fp);
		fp=NULL;
	}
	else if(in_put==3)
	{
		//打开文件 
		fp=fopen(filename[2],"a");
		if(fp==NULL){
			printf("Can't open %s",filename[2]);
			return;
		}
		//调用子函数 
		add_open(fp,stu_ptr);
		//关闭文件 
		fclose(fp);
		fp=NULL;
	}
	else{
		//利用goto跳转语句处理输入异常，提高用户体验
		printf("输入无效，请输入正确的班次（1=白天班/2=夜班/3=四点班）！\n");
		goto error_again;
	}
}
void add_open(FILE *fpd,basic *stu_ptr)
{
	//检查传递的形参 
	if(fpd==NULL||stu_ptr==NULL)
	{
		printf("错误！文件指针或结构体指针无效\n");
		return;
	}
	//获取用户输入 
	printf("请依次输入该人员的信息（姓名/性别/工资/职位/电话/住址）：\n");
	int ret=scanf("%s%s%d%s%s%s",
	stu_ptr->name,
	stu_ptr->sex,
	&(stu_ptr->salary),
	stu_ptr->position,
	stu_ptr->telephone,
	stu_ptr->home
	);
	error_again:
	//进行输入检测并写入文件 
	if(ret==6) 
	{
		//移动文件指针到末尾 
	    fseek(fpd,0,SEEK_END);
	    //按格式写入 
	    fprintf(fpd,"%-8s%-4s%-8d%-10s%-12s%-15s\n",
	    stu_ptr->name,
	    stu_ptr->sex,
	    stu_ptr->salary,
	    stu_ptr->position,
	    stu_ptr->telephone,
	    stu_ptr->home
	    );
	    printf("人员添加完毕！\n"); 
	}
	else{
		//异常处理 
		if (ret == EOF) {
            printf("输入流异常或用户终止输入！\n");
            //关闭指针，退出函数 
            free(stu_ptr);
            fclose(fpd);
            return;
	    }
    printf("输入格式错误，请重新输入：\n");
    //清楚换行符 
	while (getchar() != '\n');
	//利用跳转语句处理异常输入，提升用户体验 
	goto error_again;
	}
	//关闭指针，刷新缓冲区 
	fflush(fpd);
	fclose(fpd);
	//调用菜单函数 
	menu_bar(stu_ptr);
}
//删除功能的主函数与子函数 
void delete_open(FILE *fpz,basic *stu_ptr,char *file_name);
void type_delete(basic *stu_ptr)
{
	//定义文件指针与变量名 
	FILE *fp;
	char filename[3][40]={"day_manage","night_manage","four_manage"};
	char input_time[20];
	int in_put=0;
	printf("请输入您要查看的班次（1=白天班/2=夜班/3=四点班）：\n");
	error_start: 
	//获取用户输入,同时清除缓冲区 
	scanf("%d",&in_put);
	int c;
	while((c=getchar())!='\n'&&c!=EOF); 
	if(in_put==1)
	{
		//打开文件 
		fp=fopen(filename[0],"r");
		if(fp==NULL)
		{
			printf("Can't open %s",filename[0]);
			return;
		}
		//调用函数 
		delete_open(fp,stu_ptr,filename[0]);
	}
	else if(in_put==2)
	{
		//打开文件 
		fp=fopen(filename[1],"r");
		if(fp==NULL)
		{
			printf("Can't open %s",filename[1]);
			return;
		}
		//调用函数 
		delete_open(fp,stu_ptr,filename[1]);
	}
	else if(in_put==3)
	{
		//打开文件 
		fp=fopen(filename[2],"r");
		if(fp==NULL)
		{
			printf("Can't open %s",filename[2]);
			return;
		}
		//调用函数 
		delete_open(fp,stu_ptr,filename[2]);
	}
	else
	{
		//利用goto跳转语句处理异常输入，提升用户体验 
		printf("输入无效，请输入正确的班次（1=白天班/2=夜班/3=四点班）！\n");
		goto error_start;
	}
}
//删除功能的子函数 
void delete_open(FILE *fpz,basic *stu_ptr,char *file_name)
{
	//处理异常形参 
	if(fpz==NULL||stu_ptr==NULL)
	{
		printf("错误！文件指针或结构体指针无效\n");
		return;
	}
	//检测变量 
	int is_delete=0;
	//创建临时文件并打开 
	const char*tem_file="tem_file.txt";
	FILE *fp1;
	if((fp1=fopen(tem_file,"w"))==NULL)
	{
		printf("can't open %s\n",tem_file);
		return; 
	}
	//获取姓名 
	char names[10];
	printf("请输入您要删除的人员姓名：\n");
	fgets(names,sizeof(names),stdin);
	//清除换行符 
	int len=strlen(names);
	if(len>0&&names[len-1]=='\n')
	{
		names[len-1]='\0';
	}
	rewind(fpz);
	//循环读取文件 
	while((fscanf(fpz,"%s%s%d%s%s%s",
	stu_ptr->name,
	stu_ptr->sex,
	&(stu_ptr->salary),
	stu_ptr->position,
	stu_ptr->telephone,
	stu_ptr->home 
	))!=EOF)
	{
		//若未读取到目标文件，则写入临时文件 
		if(strcmp(stu_ptr->name,names)!=0){
			fprintf(fp1,"%-8s%-4s%-8d%-10s%-12s%-15s\n",
	        stu_ptr->name,
	        stu_ptr->sex,
	        stu_ptr->salary,
	        stu_ptr->position,
	        stu_ptr->telephone,
	        stu_ptr->home
	        );
		}
	else{
		is_delete=1;
	}
    }
    //关闭指针，并初始化为空指针 
    fclose(fpz);
	fpz=NULL; 
	fclose(fp1);
	fp1=NULL;
	//若读取到文件
	if(is_delete)
	{
		//删除源文件 
		if(remove(file_name)!=0){
			printf("无法删除源文件\n");
			remove(tem_file);
			return;
		}
		//将临时文件重新命名 
		if(rename(tem_file,file_name)!=0){
			printf("无法重命名！\n");
			remove(tem_file);
			return;
		}
		printf("删除成功，%s已被移除，后续已前移\n",names);
    }
    else{
    	    //处理未找到的情况 
			remove(tem_file);
			printf("未找到%s\n",names);
		}
	//调用菜单函数 
	menu_bar(stu_ptr);
}
//修改功能的主函数与子函数 
void change_open(FILE*fpq,basic*stu_ptr,char *file_name);
void type_change(basic *stu_ptr)
{
	//定义文件指针和文件名 
	FILE *fp;
	char filename[3][40]={"day_manage","night_manage","four_manage"};
	char input_time[20];
	int in_put=0;
	printf("请输入您要查看的班次（1=白天班/2=夜班/3=四点班）：\n");
	error_start: 
	//获取用户输入,同时清除缓冲区 
	scanf("%d",&in_put);
	int c;
	while((c=getchar())!='\n'&&c!=EOF); 
	//根据用户输入调用对应的子函数 
	if(in_put==1) 
	{
		//打开文件 
		fp=fopen(filename[0],"r");
		if(fp==NULL)
		{
			printf("Can`t open %s",filename[0]);
			return;
		}
		//调用子函数，传递文件指针 
		change_open(fp,stu_ptr,filename[0]);
	}
	else if(in_put==2)
	{
		//打开文件 
		fp=fopen(filename[1],"r");
		if(fp==NULL)
		{
			printf("Can`t open %s",filename[1]);
			return;
		}
		//调用子函数，传递文件指针 
		change_open(fp,stu_ptr,filename[1]);
	}
	else if(in_put==3)
	{
		//打开文件 
		fp=fopen(filename[2],"r");
		if(fp==NULL)
		{
			printf("Can`t open %s",filename[2]);
			return;
		}
		//调用子函数，传递文件指针 
		change_open(fp,stu_ptr,filename[2]);
	}
	else
	{
		//通过goto处理异常输入，提高用户体验 
		printf("输入无效，请输入正确的班次（1=白天班/2=夜班/3=四点班）！\n");
		goto error_start;
	}
}
//修改功能的子函数 
void change_open(FILE*fpq,basic*stu_ptr,char *file_name)
{
	//处理异常形参 
	if(fpq==NULL||stu_ptr==NULL)
	{
		printf("错误！文件指针或结构体指针无效\n");
		return;
	}
    int is_delete=0;
    //建立临时文件 
	const char*tem_file="tem_file.txt";
	FILE *fp1;
	//打开临时文件 
	if((fp1=fopen(tem_file,"w"))==NULL)
	{
		printf("can't open %s\n",tem_file);
		return; 
	}
	//获取姓名同时清除换行符 
	char names[20];
	printf("请输入您要修改的人员姓名：\n");
	fgets(names,sizeof(names),stdin);
	int len=strlen(names);
	if(len>0&&names[len-1]=='\n')
	{
		names[len-1]='\0';
	}
	//重置文件指针 
	rewind(fpq);
	//循环读取文件内容 
	while((fscanf(fpq,"%s%s%d%s%s%s",
	stu_ptr->name,
	stu_ptr->sex,
	&(stu_ptr->salary),
	stu_ptr->position,
	stu_ptr->telephone,
	stu_ptr->home 
	))!=EOF)
	{
		//若未读取到目标信息，则写入临时文件 
		if(strcmp(stu_ptr->name,names)!=0){
			fprintf(fp1,"%-8s%-4s%-8d%-10s%-12s%-15s\n",
	        stu_ptr->name,
	        stu_ptr->sex,
	        stu_ptr->salary,
	        stu_ptr->position,
	        stu_ptr->telephone,
	        stu_ptr->home
	        );
		}else{
			//若读到目标信息，则做好记录 
			is_delete=1;
        }
    }
    //目标信息处理 
    if(is_delete)
    {
    	//移动指针到文件结尾 
    	fseek(fp1,0,SEEK_END);
    	//储存用户输入 
    	printf("请输入该成员的最新消息：\n");
        scanf("%s%s%d%s%s%s",
	    stu_ptr->name,
	    stu_ptr->sex,
	    &(stu_ptr->salary),
	    stu_ptr->position,
	    stu_ptr->telephone,
	    stu_ptr->home
	    );
	    //写入临时文件 
	    fprintf(fp1,"%-8s%-4s%-8d%-10s%-12s%-15s\n",
	    stu_ptr->name,
	    stu_ptr->sex,
	    stu_ptr->salary,
	    stu_ptr->position,
	    stu_ptr->telephone,
	    stu_ptr->home
	    );
	    printf("人员修改完毕\n");
	}
	//关闭源文件和临时文件指针 
	fclose(fpq);
	fpq=NULL;
	fclose(fp1);
	fp1=NULL; 
	//文件处理 
	if(is_delete)
	{
		//关闭源文件 
		if(remove(file_name)!=0){
			printf("无法删除源文件\n");
			//异常处理，删除临时文件 ，防止占用内存 
			remove(tem_file);
			return;
		}
		//重命名 
		if(rename(tem_file,file_name)!=0){
			printf("无法重命名！\n");
			remove(tem_file);
			return;
		}
		printf("修改成功！%s的信息已更新\n",names);
    }
		else{
			//异常处理，删除临时文件 ，防止占用内存
			remove(tem_file);
			printf("未找到%s\n",names);
		}
	//调用菜单函数 
    menu_bar(stu_ptr);
}
//排序功能子函数 
void sort_single(const char *file_name)
{
	//定义变量 
	int i=0,j=0;
	basic *live_ptr=NULL;   //动态指针 
	basic stu_ptr;
	int emp_num=0;
	int cur_capacity=4;
	//通过malloc创建动态内存 
	live_ptr=(basic*)malloc(cur_capacity*sizeof(basic));
	//对创建失败的处理 
	if(live_ptr==NULL)
	{
		printf("初始化内存失败！\n");
		return;
	} 
	//定义文件指针并打开目标文件 
	FILE *fp_1;
	fp_1=fopen(file_name,"r");
	if(fp_1==NULL)
	{
		printf("Can't open %s",file_name);
		free(live_ptr);
		live_ptr=NULL;
		return;
	}
	rewind(fp_1);
	//循环读取文件信息 
	while((fscanf(fp_1,"%s%s%d%s%s%s",
	stu_ptr.name,
	stu_ptr.sex,
	&(stu_ptr.salary),
	stu_ptr.position,
	stu_ptr.telephone,
	stu_ptr.home 
	))!=EOF)
	{
		//判断需不需要扩大动态内存 
		if(emp_num>=cur_capacity)
		{
			//扩大人员容量 
			cur_capacity*=2;
			//用realloc扩大动态内存 
			basic *wid_ptr=(basic*)realloc(live_ptr,cur_capacity*sizeof(basic));
			//扩充失败处理 
			if(wid_ptr==NULL)
			{
				printf("内存扩充失败！\n");
				//技术关闭指针 
				fclose(fp_1);
				free(live_ptr);
				live_ptr=NULL;
				return;
			}
			//传递指针 
			live_ptr=wid_ptr;
		}
		//将读取到的内容写入动态内存中储存起来
		live_ptr[emp_num]=stu_ptr;
		//人员数量加一 
		emp_num++;
    }
    //人员数量为零的情况 
    if(emp_num==0)
    {
    	printf("文件%s无成员信息！\n",file_name);
    	//及时关闭指针 
    	free(live_ptr);
    	live_ptr=NULL;
    	fclose(fp_1);
    	return;
	}
	//关闭文件指针 
	fclose(fp_1);
	fp_1=NULL;
	//将动态内存中储存的信息进行排序 
	for(i=0;i<emp_num-1;i++)
	{
		for(j=0;j<emp_num-1-i;j++)
		{
			if(live_ptr[j].salary<live_ptr[j+1].salary)
			{
				basic temp=live_ptr[j+1];
				live_ptr[j+1]=live_ptr[j];
				live_ptr[j]=temp;
			}
		}
	}
	//创建临时文件 
	char tem_file[50];
	sprintf(tem_file,"tem_%s.txt",file_name);
	//打开临时文件 
	FILE *fp;
	if((fp=fopen(tem_file,"w"))==NULL) 
	{
		printf("can't open %s\n",tem_file);
		free(live_ptr);
		live_ptr=NULL;
		return; 
	}
	//将动态内存中储存的信息循环写入临时文件 
	for(i=0;i<emp_num;i++)
	{
		fprintf(fp,"%-8s%-4s%-8d%-10s%-12s%-15s\n",
		live_ptr[i].name,
		live_ptr[i].sex,
		live_ptr[i].salary,
		live_ptr[i].position,
		live_ptr[i].telephone,
		live_ptr[i].home
		);
	}
	//关闭临时文件指针 
	fclose(fp);
	fp=NULL;
	//删除源文件 
	if(remove(file_name)!=0){
		//异常处理 
		printf("无法删除源文件\n");
		//及时关闭临时文件和动态指针 
		remove(tem_file);
		free(live_ptr);
		live_ptr=NULL;
		return;
	}
	//将临时文件重命名 
	if(rename(tem_file,file_name)!=0){
		printf("无法重命名！\n");
		//异常处理，及时关闭临时文件和动态指针 
		remove(tem_file);
		free(live_ptr);
		live_ptr=NULL;
		return;
	}
	printf("%s排序完成！\n",file_name);
	if(live_ptr!=NULL)
	{
	    //释放动态指针 
		free(live_ptr);
		live_ptr=NULL;
	}
}
//排序功能的主函数 
void sort_main()
{
	//定义文件名 
	char filename[3][40]={"day_manage","night_manage","four_manage"};
	sort_single(filename[0]);
	sort_single(filename[1]);
	sort_single(filename[2]);
	basic stu;
	//调用子函数 
	menu_bar(&stu);
}
//统计功能的子函数 
void statistic_single(const char *file_name)
{
	//定义需要统计的变量和动态指针 
	int i=0,j=0;
	basic *live_ptr=NULL;
	basic stu_ptr;
	float average=0; 
	long long sum=0;
	float media=0;
	int salary5000=0;
	int manage=0,tech=0;
	int emp_num=0;
	int cur_capacity=4;
	//通过malloc建立动态内存 
	live_ptr=(basic*)malloc(cur_capacity*sizeof(basic));
	//初始化内存失败处理 
	if(live_ptr==NULL)
	{
		printf("初始化内存失败！\n");
		return;
	} 
	//定义文件指针，打开文件 
	FILE *fp_1;
	fp_1=fopen(file_name,"r");
	if(fp_1==NULL)
	{
		//异常处理，释放动态指针和内存指针 
		printf("Can't open %s",file_name);
		free(live_ptr);
		live_ptr=NULL;
		return;
	}
	rewind(fp_1);
	//循环读取文件内容 
	while((fscanf(fp_1,"%s%s%d%s%s%s",
	stu_ptr.name,
	stu_ptr.sex,
	&(stu_ptr.salary),
	stu_ptr.position,
	stu_ptr.telephone,
	stu_ptr.home 
	))==6)
	{
		//判断是否需要扩充动态内存 
		if(emp_num>=cur_capacity)
		{
			//扩大内存总量 
			cur_capacity*=2;
			//通过realloc扩大动态内存 
			basic *wid_ptr=(basic*)realloc(live_ptr,cur_capacity*sizeof(basic));
			if(wid_ptr==NULL)
			{
				printf("内存扩充失败！\n");
				//扩充失败，关闭指针，释放动态指针 
				fclose(fp_1);
				free(live_ptr);
				live_ptr=NULL;
				return;
			}
			//进行指针传递 
			live_ptr=wid_ptr;
		}
		//将信息写入动态内存中 
		live_ptr[emp_num]=stu_ptr;
		emp_num++;//人员数量加一 
		sum+=stu_ptr.salary;
		//通过条件语句统计统计人员信息 
		if(stu_ptr.salary>=5000)
		{
			salary5000++;   //工资5000以上人数 
		}
		if(strcmp(stu_ptr.position,"管理岗位")==0)
		{
			manage++;       //经理人数 
		}
		if(strcmp(stu_ptr.position,"技术岗位")==0)
		{
			tech++;         //技术人员数量 
		} 
    }
    //人员数量为零的处理 
    if(emp_num==0)
    {
    	printf("文件%s无成员信息！\n",file_name);
    	free(live_ptr);
    	live_ptr=NULL;
    	fclose(fp_1);
    	return;
	}
	//关闭文件指针 
	fclose(fp_1);
	fp_1=NULL;
	average=(float)sum/emp_num;      //平均工资
	//将动态内存中的人员信息进行排序 
	for(i=0;i<emp_num-1;i++)
	{
		for(j=0;j<emp_num-1-i;j++)
		{
			if(live_ptr[j].salary<live_ptr[j+1].salary)
			{
				basic temp=live_ptr[j+1];
				live_ptr[j+1]=live_ptr[j];
				live_ptr[j]=temp;
			}
		}
	}
	//计算中位数 
	if(emp_num%2==0)
	{
		media=(live_ptr[emp_num/2].salary+live_ptr[(emp_num/2)-1].salary)/2;  //人员总数为偶数 
	}
	else{
		media=live_ptr[(emp_num-1)/2].salary;                                 //人与数量为奇数 
	}
	//释放动态内存 
	if(live_ptr!=NULL)
	{
		free(live_ptr);
		live_ptr=NULL;
	}
	//输出统计讯息 
	printf("文件%s统计完毕\n",file_name);
	printf("员工总数：%d\n",emp_num);
	printf("工资平均数：%.2f\n",average);
	printf("工资中位数：%.2f\n",media);
	printf("工资5000元以上人员占比：%.2f%%\n",((float)salary5000/emp_num)*100);
	printf("管理岗位人员占比:%.2f%%\n",((float)manage/emp_num)*100);
	printf("技术岗位人员占比%.2f%%\n",((float)tech/emp_num)*100);
	printf("管理+技术岗位合计占比：%.2f%%\n",((float)(manage+tech)/emp_num)*100); 
}
//统计功能的主函数 
void statistic_main()
{
	//定义文件名 
	char filename[3][40]={"day_manage","night_manage","four_manage"};
	statistic_single(filename[0]);
	statistic_single(filename[1]);
	statistic_single(filename[2]);
	basic stu;
	//调用子函数 
	menu_bar(&stu);
}
//菜单函数 
void menu_bar(basic *stu_ptr)
{
    int type; 
    printf("-------------------------\n");
	printf("查看信息请输入1\n");
	printf("添加信息请输入2\n");
	printf("删除信息请输入3\n");
	printf("修改信息请输入4\n");
	printf("排序信息请输入5\n"); 
	printf("统计信息请输入6\n");
	printf("结束使用请输入7\n");
	printf("-------------------------\n");
	//获取用户输入 
	scanf("%d",&type);
    getchar();
    //跳转到特定函数 
	switch(type)
	{
		case 1:
			type_search(stu_ptr);
			break;
		case 2:
			type_add(stu_ptr);
			break;
		case 3:
			type_delete(stu_ptr);
			break;
		case 4:
			type_change(stu_ptr);
			break;
		case 5:
			sort_main();
			break;
		case 6:
			statistic_main();
			break;
		case 7:
			printf("欢迎下次使用！\n");
			return;
		//异常输入处理 
		default:
			printf("请输入1~6！\n");
			menu_bar(stu_ptr);
			break;
	}
}
//主函数 
int main()
{
	basic stu;
	printf("欢迎使用员工管理系统！\n");
	//调用菜单函数 
    menu_bar(&stu);
	return 0;
}
