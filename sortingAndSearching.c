#include<stdio.h>
#include<stdlib.h>
#include<math.h>

void merge(double arr[],int start,int mid,int end){
    int n1=mid-start+1;
    int n2=end-mid;

    int i,j,k;
    double L[n1+1],R[n2+1];
    for( i=0;i<n1;i++){
        L[i]=arr[start+i];
    }
    for( j=0;j<n2;j++){
        R[j]=arr[mid+j+1];
    }
    L[n1]=INFINITY;
    R[n2]=INFINITY;

    i=0,j=0;
    for(k=start;k<=end;k++){
        if(L[i]<=R[j]){
            arr[k]=L[i];
            i++;
        }
        else {
            arr[k]=R[j];
            j++;
        }
    }


}
void merge_Sort(double arr[],int start,int end){
    if(start<end) {
    int mid=start+(end-start)/2;
    merge_Sort(arr,start,mid);
    merge_Sort(arr,mid+1,end);
    merge(arr,start,mid,end);
    }
    else return;
   
}
int main(void){
    double arr[]={3.14159, -2.71828, 0.0, 3.14158, -0.0001, 100.5, -100.5, 0.0001};
    // double arr[]={1.1, 2.2, 3.3, 4.4};
    // double arr[]={5.5, 1.1, 3.3, 2.2, 4.4};
    // double arr[]={7.7, 7.7, 7.7, 7.7};
    //double arr[]={42.0};
    // double arr[]={};
    int size=sizeof(arr)/(sizeof(arr[0]));
    printf("Sorted array below:\n");
    merge_Sort(arr,0,size-1);
    for(int i=0;i<size;i++){
        printf("%lf ",arr[i]);
    }
    printf("\n");


}