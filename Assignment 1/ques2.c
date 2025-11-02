#include <stdio.h>
int main(){
    int x,y;
    printf("Enter Your X-axis :");
    scanf("%d",&x);
    printf("Enter Your Y-axis :");
    scanf("%d",&y);

    if(x>0 && y>0){
        printf("The point (%d,%d) lies in qudrant I",x,y);
    }
    else if (x<0 && y>0)
    {
        printf("The point (%d,%d) lies in qudrant II",x,y);
    }
    else if (x<0 && y<0)
    {
        printf("The point (%d,%d) lies in qudrant III",x,y);
    }
    else if (x>0 && y<0)
    {
        printf("The point (%d,%d) lies in qudrant IV",x,y);
    }
   else if (x>0 && y==0)
    {
        printf("The point (%d,%d) lies in x-axis",x,y);
    }
    else if (x==0 && y>0)
    {
        printf("The point (%d,%d) lies in y-axis",x,y);
    }
   else if (x<0 && y==0)
    {
        printf("The point (%d,%d) lies in x-axis",x,y);
    }
    else if (x==0 && y<0)
    {
        printf("The point (%d,%d) lies in y-axis",x,y);
    }
    
    else
    {
       printf("The point (%d,%d) lies in origin",x,y);
    }
    
    return 0;
}