#include <stdio.h>
#define MAXL 100
#define MAXN 100

void WhatDoINeed(float target, float sum, float totalW, float* ptr_needed);

int main(void){
    //variable and files
    FILE* fin=fopen("grades.txt","r");
    FILE* fout=fopen("report.txt","w");
    if(fin==NULL || fout==NULL){
        printf("Could not open file\n");
        return 1;
    }
    char Name[MAXL];
    int weight[MAXN], grade[MAXN], n=0, GradeGoal;
    float sum=0, avg=0, totalW=0, target, needed;

    //get input
    while(n<MAXN && fscanf(fin, "%s %d %d", Name, &weight[n], &grade[n])==3){
        //add total
        sum=weight[n]*grade[n]+sum;
        totalW=totalW+weight[n];
        n++;
    }

    //average
    if(totalW>0){
        avg = sum/totalW;
    }
    fprintf(fout,"your current weighted average is: %.2f\n",avg);

    //"what do i need?" feature
    printf("Is there a specific grade that you want to reach?\n");
    printf("Enter 1 for yes and 0 for No: ");
    scanf("%d",&GradeGoal);

    if(GradeGoal==1){
        if(totalW>=100){
            printf("All your work is already graded, so your final grade is %.2f\n",avg);
        }else{
            printf("What final grade do you want (%%)? ");
            scanf("%f",&target);
            WhatDoINeed(target,sum,totalW,&needed);
            if(needed>100){
                printf("Not possible: you would need %.2f%% on the remaining %.0f%%.\n",needed,100-totalW);
            }else if(needed<=0){
                printf("You've already secured %.0f%%, even with 0 on the rest.\n",target);
            }else{
                printf("You need %.2f%% on the remaining %.0f%% of the course.\n",needed,100-totalW);
            }
            fprintf(fout,"To finish with %.0f%%, you need %.2f%% on the remaining work\n",target,needed);
        }
    }else if(GradeGoal!=0){
        printf("Invalid Number Inputed\n");
    }

    fclose(fin);
    fclose(fout);
    return 0;
}

void WhatDoINeed(float target, float sum, float totalW, float* ptr_needed){
    (*ptr_needed)=(target*100.0-sum)/(100.0-totalW);
    return;
}
