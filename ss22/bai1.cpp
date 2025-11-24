#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
    float grade;
} Student;

void addStudent(Student *s, int *count) {
    printf("Nhap ten: ");
    fgets(s[*count].name, 50, stdin);
    s[*count].name[strcspn(s[*count].name, "\n")] = 0;

    printf("Nhap tuoi: ");
    scanf("%d", &s[*count].age);

    printf("Nhap diem: ");
    scanf("%f", &s[*count].grade);

    (*count)++;
    getchar(); 
}

void printStudents(Student *s, int count) {
    if (count == 0) {
        printf("Chua co du lieu!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        printf("\nHoc sinh %d:\n", i+1);
        printf("Ten: %s\n", s[i].name);
        printf("Tuoi: %d\n", s[i].age);
        printf("Diem: %.2f\n", s[i].grade);
    }
}

void avgGrade(Student *s, int count) {
    if (count == 0) {
        printf("Chua co du lieu!\n");
        return;
    }
    
    float sum = 0;
    for (int i = 0; i < count; i++)
        sum += s[i].grade;

    printf("Diem trung binh: %.2f\n", sum / count);
}

int main() {
    Student s[100];
    int count = 0;
    int choice;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap hoc sinh\n");
        printf("2. Hien thi danh sach\n");
        printf("3. Tinh diem trung binh\n");
        printf("0. Thoat\n");
        printf("Chon: ");
        scanf("%d", &choice);
        getchar(); 

        switch(choice) {
            case 1: addStudent(s, &count); break;
            case 2: printStudents(s, count); break;
            case 3: avgGrade(s, count); break;
            case 0: printf("Bye!\n"); break;
            default: printf("Lua chon sai!\n");
        }

    } while (choice != 0);

    return 0;
}

