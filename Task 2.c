#include <stdio.h>
#include <string.h>

#define MAX_RECORDS 100
#define NAME_SIZE 30

typedef struct
{
    int id;
    char name[NAME_SIZE];
    char meal;
    int qty;
    float rate;
} MealRecord;

typedef struct
{
    int id;
    char name[NAME_SIZE];
    float total;
} StudentBill;

/* Function to read records from file */
int read_records(MealRecord records[])
{
    FILE *fp = fopen("mess.txt", "r");

    if (fp == NULL)
    {
        printf("Error: Cannot open mess.txt\n");
        return -1;
    }

    int count = 0;
    int line_no = 0;
    char line[200], extra;

    while (fgets(line, sizeof(line), fp) != NULL)
    {
        line_no++;

        if (strlen(line) == 1)
            continue;

        MealRecord temp;

        int result = sscanf(line, "%d %29s %c %d %f %c",
                            &temp.id,
                            temp.name,
                            &temp.meal,
                            &temp.qty,
                            &temp.rate,
                            &extra);

        if (result != 5 ||
            (temp.meal != 'B' && temp.meal != 'L' && temp.meal != 'D') ||
            temp.qty < 0 || temp.rate < 0)
        {
            printf("Malformed line: %d\n", line_no);
            continue;
        }

        if (count < MAX_RECORDS)
        {
            records[count++] = temp;
        }
    }

    fclose(fp);
    return count;
}

/* Function 1: Print raw records */
void print_records(MealRecord records[], int count)
{
    printf("\n========== RAW MEAL RECORDS ==========\n");

    printf("%-8s %-15s %-8s %-8s %-10s\n",
           "ID", "Name", "Meal", "Qty", "Rate");

    for (int i = 0; i < count; i++)
    {
        printf("%-8d %-15s %-8c %-8d %-10.2f\n",
               records[i].id,
               records[i].name,
               records[i].meal,
               records[i].qty,
               records[i].rate);
    }
}

/* Function 2: Calculate every student's total bill */
int compute_bills(MealRecord records[], int count,
                  StudentBill bills[])
{
    int students = 0;

    for (int i = 0; i < count; i++)
    {
        int j;

        for (j = 0; j < students; j++)
        {
            if (bills[j].id == records[i].id)
                break;
        }

        if (j == students)
        {
            bills[j].id = records[i].id;
            strcpy(bills[j].name, records[i].name);
            bills[j].total = 0;
            students++;
        }

        bills[j].total += records[i].qty * records[i].rate;
    }

    return students;
}

/* Function 3: Display bills and highest bill student */
void print_bills(StudentBill bills[], int students)
{
    if (students == 0)
    {
        printf("\nNo student records found.\n");
        return;
    }

    printf("\n========== STUDENT TOTAL BILLS ==========\n");

    printf("%-8s %-15s %-12s\n",
           "ID", "Name", "Total Bill");

    int highest = 0;

    for (int i = 0; i < students; i++)
    {
        printf("%-8d %-15s Rs. %.2f\n",
               bills[i].id,
               bills[i].name,
               bills[i].total);

        if (bills[i].total > bills[highest].total)
        {
            highest = i;
        }
    }

    printf("\n========== HIGHEST BILL STUDENT ==========\n");

    printf("Student ID : %d\n", bills[highest].id);
    printf("Name       : %s\n", bills[highest].name);
    printf("Total Bill : Rs. %.2f\n", bills[highest].total);
}

/* Main function */
int main()
{
    MealRecord records[MAX_RECORDS];
    StudentBill bills[MAX_RECORDS];

    printf("Name: Naga Saketh\n");
    printf("Reg No: 192525465\n");

    int count = read_records(records);

    if (count < 0)
        return 1;

    printf("\nTotal valid records: %d\n", count);

    print_records(records, count);

    int students = compute_bills(records, count, bills);

    print_bills(bills, students);

    return 0;
}