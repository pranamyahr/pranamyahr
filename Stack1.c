#include<stdio.h>
#include<stdlib.h>
#define MAX 5
int stack[MAX];
int top=-1;

void push()


{
  if(top==MAX-1)
  {
    printf("stack overflow\n");
    return;
  }
  else
  {
    int value;
    printf("enter value to add: \n");
    scanf("%d",&value);
    top++;
    stack[top]=value;

  }
}


void pop()
{
   if(top==-1)
   {
      printf("stack underflow\n");
      return;
   }
   else
      printf("deleted",stack[top]);
      stack[top]=top-1;
}


void display()


{
   if(top==-1)
     {
       printf("stack is empty");
       return;
     }
     else

     {
        int i;
        for(i=0;i<top;i++)
        {
          printf("%d",stack[i]);
        }
     }
}


int main()
{

int choice;
while(1)
{
   printf("1.push  ,  2.pop  , 3.display ,  4.exit\n");
     printf("\n enter your choice: \n");
     scanf("%d",&choice);

     switch(choice)

        {
          case 1:
                    push();
                    break;

          case 2:

                    pop();
                    break;


          case 3:
                   display();
                   break;

          case 4:
                    exit(0);

      default:
          printf("invalid choice!\n");
        }
}



  }

