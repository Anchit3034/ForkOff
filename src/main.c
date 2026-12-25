

#include "./../Include/parser.h"
#include "./../Include/executor.h"
#include "./../Include/buildins.h"
char buffer[MAX_BUFFER_LENGTH];
history histo;
env_variable env;
char **environ;

int main(void){
	//History
	histo.size=1024;
	histo.top=-1;
	histo.hist=(char**)malloc(histo.size*sizeof(char*));
	//Environment
	env.size = 100;
	env.top=-1;
	env.env_name=(char**)malloc(env.size*sizeof(char*));
	env.env_value=(char**)malloc(env.size*sizeof(char*));
	//
	//


	setbuf(stdout,NULL);
	

	signal(SIGINT,SIG_IGN);
		
	

	char command[MAXIMUM_COMMAND_LENGTH];
	while(1){
__NO_INPUT__:
		printf("$ ");

		if(fgets(command,sizeof(command),stdin)==NULL) goto __EXIT_SHELL__;


		

		if(command[0]=='\n') goto __NO_INPUT__;
		if(strncmp(command,"exit",4)==0) goto __EXIT_SHELL__;
		histo.top++;

		command[strcspn(command,"\n")]='\0';


		histo.hist[histo.top]=strndup(command,strlen(command));

		char *check=strchr(command,'=');
		if(check){
			//putenv(command);
			env.top++;
			char name[1024];
			char value[1024];
			int i=0;
			int j=0;

			for(;command[i] != '=';i++){
				name[i]=command[i];
			}
			name[i++]='\0';
			
			//value = check+1;
			
			for(;command[i]!='\0';i++,j++){
				value[j]=command[i];
			}
			value[j]='\0';
			//printf("%s ",value);

			env.env_name[env.top]=strndup(name,strlen(name));
			env.env_value[env.top]=strndup(value,strlen(value));
			//printf("Name length : %zu and value: %zu \n",strlen(name),strlen(value));
			goto __NO_INPUT__;
		}
		COMMAND cmd = command_to_emun(command);
		switch(cmd){
			case echo:
				if(redir_checker(command+5,0));
				else printer_echo(command+5);

				//print_echo(command+5);

				break;
			case pwd:
				curr_work_dir(PWD,NULL);
				break;
			case type:
				if(redir_checker(command+5,2));
				else handle_type(command+5);


				break;
			case cd:
				char *s=command+3;
				if(strncmp(s,"~",1)==0) s=getenv("HOME");
				if(chdir(s)==0);
				else printf("cd: %s: No such file or directory\n",s);
				break;
			case hist_ory:
				for(int i=0;i<=histo.top;i++){
					printf("%d %s\n",i,histo.hist[i]);
				}
				break;
			default:
				if(strchr(command,'|')!=NULL){
					system(command);
				}
				else
					command_runner(command);

				break;
		}


			
	}
__EXIT_SHELL__:
	for(int i=0;i<=histo.top;i++){
		free(histo.hist[i]);
	}
	for(int i=0;i<=env.top;i++){
		if(env.env_name[i]!=NULL) free(env.env_name[i]);
		if(env.env_value[i]!=NULL) free(env.env_value[i]);
	
	}

	free(env.env_value);
	free(env.env_name);
	free(histo.hist);
	return 0;
}
