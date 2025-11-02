#include <stdio.h>
int main(){
    int age;
    char eyeExam, writtenTest, drivingTest, medicalFitness;

    printf("Driving license selection\n");
    printf("----------------------------------------\n\n");
    printf("Enter your age =");
    scanf("%d",&age);

    if(age>=18){
        printf("Have you passed your eyesight exam? ('Y': Yes and 'N': No) ");
        scanf(" %c",&eyeExam); 
        if(eyeExam=='Y'||eyeExam=='y'){

        }
        else if(eyeExam=='N'||eyeExam=='n'){
            printf("You might need prescribed glasses\n");
        }
        else{
            printf("You enter wrong character. please restart code");
            return 1;
        }

        printf("Have you passed your written test? ('Y': Yes and 'N': No) ");
        scanf(" %c",&writtenTest); 
        if(writtenTest=='Y'||writtenTest=='y'){

        }
        else if(writtenTest=='N'||writtenTest=='n'){
            printf("You need to retake the written test\n");
        }
         else{
            printf("You enter wrong character. please restart code");
            return 1;
        }
        
        printf("Have you passed your driving test? ('Y': Yes and 'N': No) ");
        scanf(" %c",&drivingTest); 
        if(drivingTest=='Y'||drivingTest=='y'){
            if(age>60){
                printf("Do you have medical fitness certificate? ('Y': Yes and 'N': No)" );
                scanf(" %c",&medicalFitness);
                if(medicalFitness=='Y'|| medicalFitness=='y'){
                    printf("You are eligible for the license\n");
                    return 0;
                }
                else if(medicalFitness=='N'|| medicalFitness=='n'){
                    printf("You are not eligible\n");
                    return -1;
                }
                else{
                    printf("You enter wrong character. please restart code");
                    return 1;
        }

            }
            else {
                
                printf("You are eligible for the license");
                if(writtenTest=='N'||writtenTest=='n'){
                    printf(" but you need to take retake the written test\n");
                }
                return 0;
            }


        }
        else if(drivingTest=='N'||drivingTest=='n'){
            printf("You are not eligible for the license\n");
            return -1;
        }
        
    }

    else {
        printf("You are not eligible for the license\n");
        return -1;
    }
}
