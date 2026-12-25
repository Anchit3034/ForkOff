//#include<string.h>
#include "./../Include/buildins.h"




COMMAND command_to_emun(char *str){
	
	if(strncmp(str,"echo ",5)==0) return echo;
	else if(strncmp(str,"cd ",3)==0) return cd;
	else if(strncmp(str,"type ",5)==0) return type;
	else if(strncmp(str,"pwd",3)==0) return pwd;
	else if(strncmp(str,"history",7)==0) return hist_ory;
	else return de_fault;
}

QUOTING quote_to_enum(char str){
	if(str=='\'') return single_q;
	else if(str=='\"') return double_q;
	else if(str=='\\') return backslash;
	return normal;
}

void curr_work_dir(TYPE_PWD_EXE type, char *command){    
        char cwd[MAX_DIR_LENGTH]; //use enum the here
        if((getcwd(cwd,sizeof(cwd))!=NULL)){
                if(type==PWD) printf("%s\n",cwd);
                else sprintf(buffer,"%s/%s",cwd,command);
        }
        else perror("getcwd error");
}

void handle_type(char *command){
	//char *command = (char *)cmd;

	if (!strncmp(command,"echo",4) || !strncmp(command,"exit",4) || !strncmp(command,"type",4) || !strncmp(command,"pwd",3) || !strncmp(command,"cd",2)){
			printf("%s is a shell builtin\n",command);
			return;
	}
	find_path(command,1);
	return;
}

char *trim_space(char *str){
        char *start= str;
        int read=0,write=0;
        while(start[read]!='\0'){
                if(start[read]!=' ' && start[read]!='>'){
                        start[write++]=start[read];
                }
                read++;
        }
        start[write]='\0';
        return start;
}

void printer_echo(char* input){
	bool is_single_quotes=false;
	int count=0;
	bool is_double_quotes=false;
	bool is_backslash=false;
	bool env_variable=false;
	int env_count=-1;
	char env_variable_name[25];
	

	for(int i=0;input[i]!='\0' && input[i]!='>';i++){
		char curr=input[i];
		if(curr=='$'){
			env_variable=true;
			env_count=0;

			continue; 
		}
		//i will figure out the lone printing logic later

		if((curr==' ') && env_variable){
			/*for(char **envir=environ;*envir!=NULL;envir++){
				if(strncmp(env_variable_name,*envir,strlen(env_variable_name))){
					printf("%s\n",*envir);
				}
			}*/

			//printf("env size: %zu  ",strlen(env_variable_name));

			//for loop here
			//
			//
			//
			//
			//
			env_variable_name[env_count++]='\0';

			char *global_env = getenv(env_variable_name);
			if(global_env!=NULL) printf("%s \n",global_env);

			//printf("%s length %zu",env_variable_name,strlen(env_variable_name));
			else if(env.top!=-1){

				for(int j=0;j<=env.top;j++){
					if(strcmp(env_variable_name,env.env_name[j])==0){
				//	printf("Searching %d out of %d",i, env.top);
						printf("%s \n",env.env_value[j]);

						break;
					}
				}
			}
			else printf("(null)");

			
			
			//printf("%s ",getenv(env_variable_name));
			env_variable=false;
			env_count=-1;
			//printf("(null)");
		
			continue;
		}
		else if(env_variable){
			env_variable_name[env_count]=curr;
			//putchar(env_variable_name[env_count]);
			env_count++;

			continue;
		}




		if((input[i]=='1' || input[i]=='2') && input[i+1]=='>'){
			break;
		}
		

		if((is_single_quotes && curr!='\'') || (is_double_quotes && curr!='\"') || (is_backslash )){
			putchar(curr);
			is_backslash=false;
			continue;
		}
		QUOTING quote = quote_to_enum(curr);

		switch(quote){
			case single_q:
				is_single_quotes = !is_single_quotes;
				break;
			case double_q:
				is_double_quotes = !is_double_quotes;
				break;
			case backslash:
				is_backslash=true;
				break;
			default:
				if (curr!=' ' && curr!='\t'){
					putchar(curr);
					count=0;
				}else{
					if(count==0){
						putchar(' ');
						count=1;
					}
				}
				break;
		
		}
	
	}
	putchar('\n');
}

void file_redir(char *filename,char *input, TAG_OP type,TAG_OP err_flag,int cmd_num){
	
	int saved_std;
	int used_std;

	if(err_flag==ERROR){
		saved_std = dup(STDERR_FILENO);
		used_std = STDERR_FILENO;
	}
	
	else{
		saved_std = dup(STDOUT_FILENO);
		used_std = STDOUT_FILENO;
	}


	if(saved_std<0){
		perror("Failed to dup");
		return;
	}
	int fd;
	if(type==APPEND) fd = open(filename, O_WRONLY | O_CREAT | O_APPEND, 0644);
	
	else fd = open(filename,O_WRONLY | O_CREAT | O_TRUNC, 0644);


	if(fd < 0){
		perror("failed redirecting");
		return;
	}
	
	if(dup2(fd,used_std)<0){
		printf("dup2 failed to redirect");
		return;
	}

	close(fd);
	if(cmd_num==0) printer_echo(input);
	else{
		char *str=strtok(input," ");
		handle_type(str);
	}


	fflush(stdout);
	if(dup2(saved_std,used_std)<0){
		printf("dup2 failted to redir");
		return;
	}
	close(saved_std);

}

void redir_signal(char **redir_ptr,char *file_name,TAG_OP *type,TAG_OP *err_flag){
	if(strncmp(*redir_ptr-1,"2>",2)==0){
		*err_flag=ERROR;
	}
	if(strncmp(*redir_ptr,">>",2)==0){
		*type = APPEND;
	}
	*redir_ptr += strlen(file_name);

}

bool redir_checker(char *input, int command_num){ //0=echo 1= type
	char *redirect_ptr = strchr(input,'>');
	if(redirect_ptr!=NULL){

// temp solution
		
		char *table[MAXIMUM_COMMAND_LENGTH];
		tokenisation(table,redirect_ptr+1,">");

		//tokenisation(table,redirect_ptr+1,">> ");
	
		int i=0;
		while(table[i]!=NULL){
			
			TAG_OP type=WRITE; //for type 1 for append 0 ,for write only
			TAG_OP err_flag=NO_ERR;

			redir_signal(&redirect_ptr,table[i],&type,&err_flag);
			trim_space(table[i]);
			file_redir(table[i++],input,type,err_flag,command_num);
			
		}
		return true;
	}
	return false;
}







