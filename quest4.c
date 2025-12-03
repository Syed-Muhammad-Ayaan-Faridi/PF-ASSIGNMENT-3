#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct Library{
	int Id;
	int pop_score;
	int access_time;
};

int n_books=0;
int current_time=0;

void Add(int id,int p_score, int capacity, struct Library book[]){
	current_time++;
    for(int i=0;i<n_books;i++){
	    if(book[i].Id==id){
		    printf("\nPopularity score updated.\n");
            book[i].pop_score=p_score;
            book[i].access_time=current_time;
            return;
	    }   
    }
	
	if(n_books<capacity){
		book[n_books].Id=id;
		book[n_books].pop_score=p_score;
		book[n_books].access_time=current_time;
		n_books++;
	}
	else{
		int lra=0; //least recently accessed
		for(int i=1;i<capacity;i++){
			if(book[i].access_time<book[lra].access_time){
				lra=i;
			}
		}
		book[lra].Id=id;
		book[lra].pop_score=p_score;
		book[lra].access_time=current_time;
	}
}

int AccessBook(int id, struct Library book[]){
	current_time++;
	for(int i=0;i<n_books;i++){
		if(book[i].Id==id){
			book[i].access_time=current_time;
			return book[i].pop_score;
		}
		else{
			printf("Book not found!\n");
			return -1;
		}
	}
}

int main(){
	int capacity, Q;
	int id, p_score;
	char operation[10];
	
	printf("Enter the capacity of the shelf:");
	scanf("%d",&capacity);
	printf("\nEnter number of operations:");
	scanf("%d",&Q);
	
	struct Library* book=(struct Library*)malloc(capacity * sizeof(struct Library));
	
	for(int i=0;i<Q;i++){
		printf("\nWhat operation do you want to conduct:\n1.add\n2.access\n");
		scanf("%s",operation);
		
		if(strcmp(operation,"add")==0){
			printf("Enter Book ID:");
        	scanf("%d",&id);
        	printf("\nEnter the popularity score of the book:");
        	scanf("%d",&p_score);
        	Add(id,p_score,capacity,book);
		}
		else if(strcmp(operation,"access")==0){
			printf("ENter book ID:");
			scanf("%d",&id);
			int result=AccessBook(id,book);
			printf("\n%d",result);
		}
		else{
			printf("Invalid operation number! Try again.\n");
		}
	}
	
	free(book);
	return 0;
}