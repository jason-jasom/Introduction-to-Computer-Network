#include <stdio.h>
#include <sys/socket.h> 
#include <netinet/in.h> 
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>
#define PORT 80

int main(int argc, char const *argv[]){

	int l;
	char url[1000];
	char ip[1000];
	printf("Enter the host name: ");
	scanf("%s",url);
	char method[10] = "GET ";
	char body[1000];
	char tail[20] = " HTTP/1.0\r\n\r\n";
	char buffer[100000] = {0};
	
	int j;
	for(j=0;j<strlen(url);j++){
		if(url[j]=='/'){
			break;
		}
	}
	
	for(int i=0;i<j;i++){
		ip[i]=url[i];
	}

	body[0]='/';
	for(int i=0;i+j+1<strlen(url);i++){
		body[1+i]=url[j+1+i];
	}
	
	
	char request[1024];
	for(int i=0;i<strlen(method);i++){
		request[i]=method[i];
	}
	l=strlen(method);
	for(int i=0;i<strlen(body);i++){
		request[l+i]=body[i];
	}
	l=strlen(request);
	for(int i=0;i<strlen(tail);i++){
		request[l+i]=tail[i];
	}
	
	printf("request:\n");
	printf("%s\n",request);
	
	struct sockaddr_in server_address;
	memset(&server_address,0,sizeof(server_address));
	server_address.sin_family = AF_INET;
	server_address.sin_port = htons( PORT );
	struct hostent *h = gethostbyname(ip);
	memcpy(&server_address.sin_addr, h->h_addr_list[0], h->h_length);
	
	//client
	int sock = 0;
	if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0){
		printf("\n Socket creation error \n");
		return -1;
	}
	if (connect(sock, (struct sockaddr *)&server_address, sizeof(server_address)) < 0){
		printf("\nConnection Failed \n");
		return -1;
	}
	printf("connect success\n");

	//client
	send(sock , request , strlen(request) , 0 );
	printf("request send success\n");
	read( sock , buffer, 100000);
	
	printf("reading finish\n");
	
	
	const char* f = "<>";
	
	char *p;
    p = strtok(buffer, f);
    	
    	
    printf("------------- hyperlinks---------------\n");

	int num=0;
    	
    	
    while(p!=NULL){
    	if(strlen(p)>7){
    		if(p[0]=='a'&&p[1]==' '&&p[2]=='h'&&p[3]=='r'&&p[4]=='e'&&p[5]=='f'&&p[6]=='='){
    			char p0[100000];			
    			int i;
    			for(i=8;i<strlen(p);i++){
    				if(p[i]=='"'){
    					break;
    				}
    			}
    			memcpy(p0,p+8,i-8);    				
    			printf("%s\n",p0);
				memset(p0,'\0',sizeof(char)*10000);
				num+=1;
    		}
    	}
    	p = strtok(NULL, f);
    }

	printf("total number: %d\n",num);

	return 0;
}