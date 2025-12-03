#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
struct employeedata
{
    char employeeID[20];
    char Name[100];
    char Designation[100];
    int Salary;
};
void displayEmployee(struct employeedata *emp, int n);
void findHighestSalary(struct employeedata *arr,int n);
void searchEmployee(struct employeedata *arr,int n);

int main(){
    int n,Totalemployee,Choice;
    struct employeedata *employee;
    printf("Enter the total number of employee in Company");
    scanf("%d",&Totalemployee);
    employee = (struct employeedata *)malloc(Totalemployee*sizeof(struct employeedata));
    if (employee == NULL)
    {
        printf("Memory not allocated\n");
    }
    else
    {
        //printing menu
        printf("---------------Menu---------------");
        printf("\n1.Input Record\n2.Display Employee Record\n3.Find Highest Salary\n4.Search Employee\n5. Exit");
        printf("\nEnter Your Choice");
        scanf("%d",&Choice);
        while (Choice != 5)
        {
            switch (Choice)
            {
            case 1:
                printf("Enter the number of employee data you want to enter?");
                scanf("%d",&n);
                for (int i = 0; i < n; i++)
                {
                    getchar();
                    printf("Enter the Employee Id for Employee %d",i+1);
                    fgets(employee[i].employeeID,sizeof(employee[i].employeeID),stdin);
                    printf("Enter Name of Employee %d",i+1);
                    fgets(employee[i].Name,sizeof(employee[i].Name),stdin);
                    printf("Enter Designation of Employee %d",i+1);
                    fgets(employee[i].Designation,sizeof(employee[i].Designation),stdin);
                    printf("Enter Salary of Employee %d",i+1);
                    scanf("%d",&employee[i].Salary);
                }
                break;
            case 2:
                displayEmployee(employee,n);
                break;
            case 3:
                findHighestSalary(employee,n);
                break;
            case 4:
                searchEmployee(employee,n);
                break;
            default:
                break;
            }
            printf("---------------Menu---------------");
            printf("\n1.Input Record\n2.Display Employee Record\n3.Find Highest Salary\n4.Search Employee\n5. Exit");
            printf("\nEnter Your Choice");
            scanf("%d",&Choice);
        }
    }
    return 0;
}

void displayEmployee(struct employeedata *emp, int n){
    for (int i = 0; i < n; i++)
    {
        printf("Record for Employee %d\n",i+1);
        printf("------------------------\n");
        printf("Name : %s\n",emp[i].Name);
        printf("Employee ID : %s\n",emp[i].employeeID);
        printf("Designation : %s\n",emp[i].Designation);
        printf("Salary : %d\n",emp[i].Salary);
    }
    return;
}

void findHighestSalary(struct employeedata *arr,int n){
    int Largest = arr[0].Salary, Largestindex = 0;
    for (int i = 1; i < n; i++)
    {
        if (arr[i].Salary > Largest)
        {
            Largest = arr[i].Salary;
            Largestindex = i;
        }
    }
    
    printf("Record for Highest Paid Employee\n");
    printf("------------------------\n");
    printf("Name : %s\n",arr[Largestindex].Name);
    printf("Employee ID : %s\n",arr[Largestindex].employeeID);
    printf("Designation : %s\n",arr[Largestindex].Designation);
    printf("Salary : %d\n",arr[Largestindex].Salary);
    printf("------------------------\n");
    return;
}

void searchEmployee(struct employeedata *arr,int n){
    int searchChoice;
    char name[100],id[100];
    printf("Searching Menu\n1. By Name\n2. By ID\nEnter your Choice");
    scanf("%d",&searchChoice);
    getchar();
    switch (searchChoice)
    {
    case 1:
        printf("Enter Name to search: ");
        fgets(name,sizeof(name),stdin);
        //lowercase
        for (int i = 0; i < n; i++)
        {
            if(strcasecmp(arr[i].Name,name) == 0){
                printf("---------Result--------");
                printf("\nName : %s\n",arr[i].Name);
                printf("Employee ID : %s\n",arr[i].employeeID);
                printf("Designation : %s\n",arr[i].Designation);
                printf("Salary : %d\n",arr[i].Salary);
                return;
            }
            
        }
        printf("Not found");
        break;
    case 2:
        printf("Enter Name to search: ");
        fgets(id,sizeof(id),stdin);
        for (int i = 0; i < n; i++)
        {
            if(strcasecmp(arr[i].employeeID,id) == 0){
                printf("---------Result--------");
                printf("\nName : %s\n",arr[i].Name);
                printf("Employee ID : %s\n",arr[i].employeeID);
                printf("Designation : %s\n",arr[i].Designation);
                printf("Salary : %d\n",arr[i].Salary);
                return;
            }
        }
        printf("id not found");
        break;
    default:
        break;
    }
}