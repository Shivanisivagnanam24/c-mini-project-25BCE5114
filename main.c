/*  
Project Title: Attendance Manager System
Student Name: S Shivani
Register No: 25BCE5114
*/ 
#include <stdio.h>
#include <string.h>

#define MAX 100
#define DATE_LEN 20
#define NAME_LEN 50

/* Structure to store student details */
struct Student{
    int regNo;
    char name[NAME_LEN];
    char attendance[MAX];
};

/* Global course details */
char courseName[NAME_LEN]="";
int classNo;
char slot[NAME_LEN];
char facultyName[NAME_LEN];

/* Attendance dates */
char dates[MAX][DATE_LEN];
int dateCount=0;

/* Function declarations */
void setCourseDetails();
void addStudent();
void markAttendance();
void displayStudents();
void listShortage();
void classAverage();
void saveFile(struct Student sList[],int n);
void loadFile();
int loadStudents(struct Student sList[]);

/*----------------------------------------------------*/
/* Enter course details once at program start */
void setCourseDetails(){

    printf("Enter Course Name: ");
    scanf(" %[^\n]",courseName);
    printf("You entered Course Name: %s\n",courseName);

    printf("Enter Class Number: ");
    scanf("%d",&classNo);
    printf("You entered Class Number: %d\n",classNo);

    printf("Enter Slot: ");
    scanf(" %[^\n]",slot);
    printf("You entered Slot: %s\n",slot);

    printf("Enter Faculty Name: ");
    scanf(" %[^\n]",facultyName);
    printf("You entered Faculty Name: %s\n",facultyName);

    printf("\nCourse: %s\nClass: %d\nSlot: %s\nFaculty: %s\n",
           courseName,classNo,slot,facultyName);

    struct Student temp[MAX];
    saveFile(temp,0);
}

/*----------------------------------------------------*/
/* Save course details, students and attendance to file */
void saveFile(struct Student sList[],int n){

    FILE *fp=fopen("attendance.txt","w");

    if(!fp){
        printf("File Error\n");
        return;
    }

    fprintf(fp,"Course:%s\nClassNo:%d\nSlot:%s\nFaculty:%s\n",
            courseName,classNo,slot,facultyName);

    fprintf(fp,"RegNo,Name");

    /* Write attendance dates */
    for(int i=0;i<dateCount;i++)
        fprintf(fp,",%s",dates[i]);

    fprintf(fp,"\n");

    /* Write student records */
    for(int i=0;i<n;i++){

        fprintf(fp,"%d,%s",sList[i].regNo,sList[i].name);

        for(int j=0;j<dateCount;j++)
            fprintf(fp,",%c",sList[i].attendance[j]);

        fprintf(fp,"\n");
    }

    fclose(fp);
}

/*----------------------------------------------------*/
/* Load course details and dates from file */
void loadFile(){

    FILE *fp=fopen("attendance.txt","r");
    if(!fp) return;

    char line[1000];
    dateCount=0;

    fgets(line,sizeof(line),fp);
    sscanf(line,"Course:%[^\n]",courseName);

    fgets(line,sizeof(line),fp);
    sscanf(line,"ClassNo:%d",&classNo);

    fgets(line,sizeof(line),fp);
    sscanf(line,"Slot:%[^\n]",slot);

    fgets(line,sizeof(line),fp);
    sscanf(line,"Faculty:%[^\n]",facultyName);

    /* Extract dates from header row */
    if(fgets(line,sizeof(line),fp)){

        int i=0,col=0,k=0;
        char temp[DATE_LEN];

        while(line[i]!='\0' && line[i]!='\n'){

            if(line[i]==','){

                temp[k]='\0';

                if(col>=2){
                    strcpy(dates[dateCount],temp);
                    dateCount++;
                }

                k=0;
                col++;
            }
            else
                temp[k++]=line[i];

            i++;
        }

        temp[k]='\0';

        if(col>=2){
            strcpy(dates[dateCount],temp);
            dateCount++;
        }
    }

    fclose(fp);
}

/*----------------------------------------------------*/
/* Load students from file */
int loadStudents(struct Student sList[]){

    FILE *fp=fopen("attendance.txt","r");
    if(!fp) return 0;

    char line[1000];
    int count=0;

    /* Skip course info lines */
    for(int i=0;i<5;i++)
        fgets(line,sizeof(line),fp);

    while(fgets(line,sizeof(line),fp)){

        int i=0;
        sList[count].regNo=0;

        while(line[i]!=',' && line[i]!='\0'){
            sList[count].regNo=sList[count].regNo*10+(line[i]-'0');
            i++;
        }

        i++;

        int k=0;

        while(line[i]!=',' && line[i]!='\0' && line[i]!='\n')
            sList[count].name[k++]=line[i++];

        sList[count].name[k]='\0';
        i++;

        /* Read attendance values */
        for(int j=0;j<dateCount;j++){

            while(line[i]==',') i++;

            if(line[i]=='P'||line[i]=='A')
                sList[count].attendance[j]=line[i];
            else
                sList[count].attendance[j]='-';

            while(line[i]!=',' && line[i]!='\0' && line[i]!='\n')
                i++;
        }

        count++;
    }

    fclose(fp);
    return count;
}

/*----------------------------------------------------*/
/* Add a new student */
void addStudent(){

    struct Student s;

    printf("Enter RegNo: ");
    scanf("%d",&s.regNo);
    printf("You entered RegNo: %d\n",s.regNo);

    printf("Enter Name: ");
    scanf(" %[^\n]",s.name);
    printf("You entered Name: %s\n",s.name);

    struct Student temp[MAX];
    int n=loadStudents(temp);

    /* Check duplicate RegNo */
    for(int i=0;i<n;i++)
        if(temp[i].regNo==s.regNo){
            printf("Student already exists\n");
            return;
        }

    for(int i=0;i<dateCount;i++)
        s.attendance[i]='-';

    temp[n]=s;
    n++;

    saveFile(temp,n);

    printf("Student added successfully\n");
}

/*----------------------------------------------------*/
/* Mark attendance for students */
void markAttendance(){

    loadFile();

    struct Student sList[MAX];
    int n=loadStudents(sList);

    if(n==0){
        printf("No students available\n");
        return;
    }

    char newDate[DATE_LEN];

    printf("Enter Date (YYYY-MM-DD): ");
    scanf("%s",newDate);
    printf("You entered Date: %s\n",newDate);

    int index=-1;

    for(int i=0;i<dateCount;i++)
        if(strcmp(dates[i],newDate)==0)
            index=i;

    /* Add new date if not present */
    if(index==-1){

        index=dateCount;
        strcpy(dates[dateCount],newDate);
        dateCount++;

        for(int i=0;i<n;i++)
            sList[i].attendance[index]='-';
    }

    /* Take attendance input */
    for(int i=0;i<n;i++){

        char status;

        printf("RegNo:%d Name:%s (P/A): ",
               sList[i].regNo,sList[i].name);

        scanf(" %c",&status);
        printf("You entered: %c\n",status);

        if(status=='P'||status=='p')
            sList[i].attendance[index]='P';
        else
            sList[i].attendance[index]='A';
    }

    saveFile(sList,n);

    printf("Attendance saved successfully\n");
}

/*----------------------------------------------------*/
/* Display students with attendance percentage */
void displayStudents(){

    loadFile();

    struct Student sList[MAX];
    int n=loadStudents(sList);

    printf("\nCourse:%s Slot:%s Faculty:%s\n",
           courseName,slot,facultyName);

    printf("\nRegNo Name");

    for(int i=0;i<dateCount;i++)
        printf(" %s",dates[i]);

    printf(" Percentage\n");

    for(int i=0;i<n;i++){

        int present=0;

        printf("%d %s",sList[i].regNo,sList[i].name);

        for(int j=0;j<dateCount;j++){

            printf(" %c",sList[i].attendance[j]);

            if(sList[i].attendance[j]=='P')
                present++;
        }

        float percent=0;

        if(dateCount>0)
            percent=(present*100.0)/dateCount;

        printf(" %.2f%%\n",percent);
    }
}

/*----------------------------------------------------*/
/* List students with attendance below 75% */
void listShortage(){

    loadFile();

    struct Student sList[MAX];
    int n=loadStudents(sList);

    printf("\nStudents with attendance <75%%\n");

    for(int i=0;i<n;i++){

        int present=0;

        for(int j=0;j<dateCount;j++)
            if(sList[i].attendance[j]=='P')
                present++;

        float percent=(dateCount>0)?(present*100.0)/dateCount:0;

        if(percent<75)
            printf("%d %s %.2f%%\n",
                   sList[i].regNo,
                   sList[i].name,
                   percent);
    }
}

/*----------------------------------------------------*/
/* Calculate class average attendance */
void classAverage(){

    loadFile();

    struct Student sList[MAX];
    int n=loadStudents(sList);

    float total=0;

    for(int i=0;i<n;i++){

        int present=0;

        for(int j=0;j<dateCount;j++)
            if(sList[i].attendance[j]=='P')
                present++;

        float percent=(dateCount>0)?(present*100.0)/dateCount:0;

        total+=percent;
    }

    if(n>0)
        printf("Class Average Attendance: %.2f%%\n",total/n);
}

/*----------------------------------------------------*/
/* Main program with menu */
int main(){

    loadFile();

    if(strlen(courseName)==0){
        printf("Enter Course Details First\n");
        setCourseDetails();
    }

    int choice;

    while(1){

        printf("\n----- Attendance Management -----\n");
        printf("1.Add Student\n");
        printf("2.Mark Attendance\n");
        printf("3.Display Students\n");
        printf("4.List Shortage\n");
        printf("5.Class Average\n");
        printf("6.Exit\n");

        printf("Enter Choice: ");
        scanf("%d",&choice);
        printf("You selected option: %d\n",choice);

        switch(choice){

            case 1: addStudent(); break;
            case 2: markAttendance(); break;
            case 3: displayStudents(); break;
            case 4: listShortage(); break;
            case 5: classAverage(); break;
            case 6: return 0;
            default: printf("Invalid choice\n");
        }
    }
}