#include<stdio.h>
#include<string.h>
// long double fact(int n){
//     if(n==0||n==1) return 1;
//     else return n*fact(n-1);

// }
// long double fibonacci( long double n){
//     if(n==0||n==1) return n;
//     else return fibonacci(n-1)+fibonacci(n-2);//very very nice ekta tree traversal(nicest) er and double stack er concept (superb just superb)
// }
int bst(int* arr,int target,int left,int right){
    if(left>right) return -1;
    int mid=(left+right)/2;
     if(arr[ mid]==target) return mid;
    else if(target<arr[mid]) return bst(arr,target,left,mid-1);
    else{
        return bst(arr,target,mid+1,right);
    }
}
int main(void){
    // printf("Enter a number to find its factorial and fibonacci series:");
    // long double n;
    // scanf("%Lf",&n);
    // printf("Factorial of %Lf is %Lf\n",n,fact(n));
    // printf(" Till %Lfth term of fibonacci series is :\n",n);
    // for(long double i=0;i<n;i++){
    //     printf("%Lf +",fibonacci(i));
    // }
    // printf("\n");
  

    int num[10]={5,9,18,20,40,60,72,84,90,100};
    int target;
    printf("Enter a number to find its position in the array:");
    scanf("%d",&target);
    int result=bst(num,target,0,9);
    if(result!=-1){
        printf("Found %d\n",num[result]);
    }
    else{
        printf("Not found\n");
    }

} 

//next monday exam :topic RECURSION,BINARY SEARCH,MERGE SORT
//recursion whose basic algorithm is stack ordering last in first out and very useful thing that recursive function 
