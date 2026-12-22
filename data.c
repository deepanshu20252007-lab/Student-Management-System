#include <stdio.h>

struct student {
    char name[100];
    int rollno;
    char branch[50];
};

void display_students(struct student s[], int n) {
    if (n == 0) {
        printf("No data found\n");
        return;
    }
    for (int i = 0; i < n; i++) {
        printf("Name: %s\n", s[i].name);
        printf("Roll No: %d\n", s[i].rollno);
        printf("Branch: %s\n\n", s[i].branch);
    }
}

int load_students(struct student s[], int max) {
    FILE *fp = fopen("students.dat", "rb");
    if (fp == NULL) {
        return 0;
    }
    int n = fread(s, sizeof(struct student), max, fp);
    fclose(fp);
    return n;
}

void save_students(struct student s[], int count) {
    FILE *fp = fopen("students.dat", "wb");
    if (fp == NULL) {
        printf("File opening failed!\n");
        return;
    }
    fwrite(s, sizeof(struct student), count, fp);
    fclose(fp);
}

int main() {
    struct student s[70];
    int count = load_students(s, 70);
    int choice;

    do {
        printf("\n---- Student Management System ----\n");
        printf("1. Add Student\n2. Display Students\n3. Search Student\n4. Exit\n5. Delete Student\n6. Update Student\n");
        printf("Enter Choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                if (count < 70) {
                    int temp_rollno;
                    int exists;

                    printf("Adding student...\n");

                    do {
                        exists = 0;
                        printf("Roll No: ");
                        scanf("%d", &temp_rollno);

                        for (int i = 0; i < count; i++) {
                            if (s[i].rollno == temp_rollno) {
                                exists = 1;
                                printf("Error: Roll number %d already exists! Please enter a different one.\n", temp_rollno);
                                break;
                            }
                        }
                    } while (exists == 1);

                    s[count].rollno = temp_rollno;
                    printf("Name: ");
                    scanf(" %[^\n]", s[count].name);
                    printf("Branch: ");
                    scanf(" %[^\n]", s[count].branch);
                    count++;
                    save_students(s, count);
                    printf("Student added successfully!\n");
                } else {
                    printf("Array full...\n");
                }
                break;
            }
            case 2: {
                display_students(s, count);
                break;
            }
            case 3: {
                printf("Enter student roll no: ");
                int temp_rollno;
                scanf("%d", &temp_rollno);
                int output = 0;
                for (int i = 0; i < count; i++) {
                    if (s[i].rollno == temp_rollno) {
                        printf("Student found...\nName: %s\nRoll No: %d\nBranch: %s\n",
                               s[i].name, s[i].rollno, s[i].branch);
                        output = 1;
                        break;
                    }
                }
                if (output == 0) {
                    printf("Student not found...\n");
                }
                break;
            }
            case 4: {
                printf("Exiting...\n");
                break;
            }
            case 5: {
                int temp_rollno;
                printf("Enter roll no of the student to delete: ");
                scanf("%d", &temp_rollno);
                int temp_index = -1;
                for (int i = 0; i < count; i++) {
                    if (temp_rollno == s[i].rollno) {
                        temp_index = i;
                        break;
                    }
                }
                if (temp_index != -1) {
                    printf("Deleted...\n");
                    for (int i = temp_index; i < count - 1; i++) {
                        s[i] = s[i + 1];
                    }
                    count--;
                    save_students(s, count);
                } else {
                    printf("Student not found...\n");
                }
                break;
            }
            case 6: {
                int temp_rollno;
                printf("Enter roll no of the student to update: ");
                scanf("%d", &temp_rollno);
                int found = 0;

                for (int i = 0; i < count; i++) {
                    if (s[i].rollno == temp_rollno) {
                        printf("Current Details -> Name: %s, Branch: %s\n", s[i].name, s[i].branch);
                        printf("Enter New Name: ");
                        scanf(" %[^\n]", s[i].name);
                        printf("Enter New Branch: ");
                        scanf(" %[^\n]", s[i].branch);
                        save_students(s, count);
                        printf("Student record updated successfully!\n");
                        found = 1;
                        break;
                    }
                }

                if (found == 0) {
                    printf("Student not found...\n");
                }
                break;
            }
            default: {
                printf("Invalid choice\n");
                break;
            }
        }
    } while (choice != 4);

    return 0;
}
