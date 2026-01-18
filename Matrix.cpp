#include<stdio.h>
#include<conio.h>
int A[10][10], B[10][10], Result[10][10], N, M, sum;

void RowSum(int a[10][10],int row,int col);
void ColSum(int a[10][10],int row,int col);
void Add(int a[10][10],int b[10][10],int row,int col);
void Sub(int a[10][10],int b[10][10],int row,int col);
void Mul(int a[10][10],int b[10][10],int row,int col);

int main()
{
	int ch;
	printf("Enter the no.of rows and column:");
	scanf("%d %d",&N,&M);
	
	printf("Enter the values of the 1st matrix:\n");
	for (int i=0;i<N;i++)
	{
	  for (int j=0;j<M;j++)
	  {
	    printf("Enter value for [%d][%d]: ",i,j);
	    scanf("%d",&A[i][j]);
	  }	
	}
	
	printf("Enter the values of the 2nd matrix:");
	for (int i=0;i<N;i++)
	{
	  for (int j=0;j<M;j++)
	  {
	    printf("Enter value for [%d][%d]: ",i,j);
	    scanf("%d",&B[i][j]);
	  }	
	}
	do
    {
	   printf("\nMatrix Menue:\n");
	   printf("1. Row Sum \n2. Column Sum \n3.Addition \n4. Subtraction \n5.Multiplication \n6.Exit");
	   printf("\nEnter your choice:");
	   scanf("%d",&ch);
	   
	   switch(ch)
	   {
	   	 case 1: RowSum(A,N,M);
	   	         break;
	   	         
	   	 case 2: ColSum(A,N,M);
	   	         break;
	   	         
	   	 case 3: Add(A,B,N,M);
	   	         break;
      
	   	 case 4: Sub(A,B,N,M);
	   	         break;
      
	   	 case 5: Mul(A,B,N,M);
	   	         break; 
	   	         
	   	 case 6: break;
	   }
	   	
	}while(ch<6);
	
	return 0;
}

void  RowSum(int a[10][10],int row,int col)
{
	for (int i=0;i<N;i++)
    {
      sum=0;
	  for (int j=0;j<M;j++)
	  {
	  	sum=sum+A[i][j];
      }
      printf("\nSum of elements of row %d= %d ",i+1,sum);
    } 
}

void  ColSum(int a[10][10],int row,int col)
{
	for (int j=0;j<M;j++)
    {
      sum=0;
	  for (int i=0;i<N;i++)
	  {
	  	sum=sum+A[i][j];
      }
      printf("\nSum of elements of column %d= %d ",j+1,sum);
    } 
}

void  Add(int a[10][10],int b[10][10],int row,int col)
{
	printf("Result of matrix Addition is:\n");
	for (int i=0;i<N;i++)
    {
      
	  for (int j=0;j<M;j++)
	  {
	  	Result[i][j]=0;
		Result[i][j]=A[i][j]+B[i][j];
	  	printf("%d ",Result[i][j]);
      }
      printf("\n");
    } 
}

void  Sub(int a[10][10],int b[10][10],int row,int col)
{
	printf("Result of matrix Subtraction is:\n");
	for (int i=0;i<N;i++)
    {
      
	  for (int j=0;j<M;j++)
	  {
	  	Result[i][j]=0;
		Result[i][j]=A[i][j]-B[i][j];
	  	printf("%d ",Result[i][j]);
      }
      printf("\n");
    } 
}

void  Mul(int a[10][10],int b[10][10],int row,int col)
{ 
  if (N==M)
  {
  	printf("\nMatrix Multiplication is possile.\n");
  	int p=N;
  	
  	printf("Result of matrix Multiplication:\n");
    for (int i=0;i<N;i++)
    {
	  for (int j=0;j<M;j++)
	  {
	    Result[i][j]=0;
	     //p changes according to the no.of cols of 1st matrix or no.of rows of 2nd matrix
	    for (int k=0;k< p;k++)
	    {
	       Result[i][j]=Result[i][j]+ A[i][k]*B[k][j];
		}
		printf("%d ",Result[i][j]);
	  }	
	  printf("\n");
    }	
  }
  else
    printf("Matrix Multiplication is not possile since no.of column of 1st matrix isnt equal to no.of rows of 2nd matrix.");
  
}
