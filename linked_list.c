#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <windows.h>
//define
typedef struct {
    char ma_ban_ghi[16];
    char ngay_ghi_nhan[16];
    char ma_co_so[16];
    char ten_co_so[64];
    char thanh_pho[32];
    char ma_quan_ly[16];
    char ten_quan_ly[64];
    char ma_khach_hang[16];
    char ten_khach_hang[64];
    char gioi_tinh_kh[16];
    int nam_sinh_kh;
    char so_dien_thoai_kh[16];
    char email_kh[100];
    char goi_tap[64];
    long long gia_goi_vnd;
    char trang_thai_the[32];
    char ma_hlv[16];
    char ten_hlv[64];
    char chuyen_mon_hlv[64];
    char bo_mon[32];
    int thoi_luong_phut;
    long long phi_pt_vnd;
    int danh_gia_kh;
    int dateKey;
} GymRecord;

typedef struct Node{
    GymRecord data;
    struct Node* next;
}Node;

typedef struct{
    Node* head;
    Node* tail;
    size_t size;
} LinkedList;

void init(LinkedList* A){
    A->head = NULL;
    A->tail = NULL;
    A->size = 0;
}
//them record vao cau truc linkedlist
bool appendRecord(LinkedList* list, GymRecord* record){
    Node* PNode = malloc(sizeof(Node));

    if(!PNode){
        return false;
    }

    PNode->data = *record;
    PNode->next = NULL;

    if(list->tail){
        list->tail->next = PNode;
    }
    else{
        list->head = PNode;
    }

    list->tail = PNode;
    list->size++;

    return true;
}

void freeList(LinkedList* list){
    while(list->head){
        Node* PNode = list->head;
        list->head = list->head->next;
        free(PNode);
    }
    *list = (LinkedList){0};
}
//luu du lieu vao 1 record
bool parseRecord(char* line, GymRecord* record){
    int read;
    read = sscanf(line,
        " %15[^,],%15[^,],%15[^,],%63[^,],%31[^,],%15[^,],%63[^,],%15[^,],%63[^,],%15[^,],%d,%15[^,],%99[^,],%63[^,],%lld,%31[^,],%15[^,],%63[^,],%63[^,],%31[^,],%d,%lld,%d",
        record->ma_ban_ghi,
        record->ngay_ghi_nhan,
        record->ma_co_so,
        record->ten_co_so,
        record->thanh_pho,
        record->ma_quan_ly,
        record->ten_quan_ly,
        record->ma_khach_hang,
        record->ten_khach_hang,
        record->gioi_tinh_kh,
        &record->nam_sinh_kh,
        record->so_dien_thoai_kh,
        record->email_kh,
        record->goi_tap,
        &record->gia_goi_vnd,
        record->trang_thai_the,
        record->ma_hlv,
        record->ten_hlv,
        record->chuyen_mon_hlv,
        record->bo_mon,
        &record->thoi_luong_phut,
        &record->phi_pt_vnd,
        &record->danh_gia_kh
    );
    if(read != 23){
        return false;
    }
    //dateKey field for insertion sort
    int year, month, day;
    if(sscanf(record->ngay_ghi_nhan, "%d-%d-%d", &year, &month, &day)!=3){
        return false;
    }
    record->dateKey = year*10000 + month*100 + day;
    return true;
}
//load du lieu csv
bool loadCSV(LinkedList* list, char* filename){
    FILE* file = fopen(filename, "r");

    if(!file){
        perror(filename);
        return false;
    }

    char line[1024];
    GymRecord record = {0};

    if(!fgets(line, sizeof(line), file) || !strchr(line, '\n')){
        fprintf(stderr, "MISSING OR INCOMPLETE CSV HEADER. \n");
        fclose(file);
        return false;
    }

    LinkedList temp;
    init(&temp);
        
    while(fgets(line, sizeof(line), file)){
        if((!strchr(line, '\n') && !feof(file)) ||
           !parseRecord(line, &record) ||
           !appendRecord(&temp, &record)){
            freeList(&temp);
            fclose(file);
            return false;
        }
    }

    bool readError = ferror(file) != 0;
    if(fclose(file) != 0 || readError){
        freeList(&temp);
        return false;
    }

    freeList(list);
    *list = temp;
    return true;
}
//Feature
// SORT - ALGORITHM
// Insertion sort - ngay_ghi_nhan (descending)
void InsertionSort_ngay_ghi_nhan(LinkedList* list){
    Node* sorted = NULL;
    Node* current = list->head;

    while(current){
        // Luu phan chua sap xep truoc khi doi lien ket.
        Node* next = current->next;

        if(!sorted || current->data.dateKey > sorted->data.dateKey){
            current->next = sorted;
            sorted = current;
        } else {
            Node* temp = sorted;
            // Chen sau cac node cung ngay de giu thu tu ban dau.
            while(temp->next && temp->next->data.dateKey >= current->data.dateKey){
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        // Luu phan tu cuoi cung de khong bi sot
        if(!current->next)
            list->tail = current;
        current = next;
    }
    list->head = sorted;
}


//Insertion sort - phi_pt_vnd (ascending)
void InsertionSort_phi_pt_vnd(LinkedList* list){
    Node* sorted = NULL;
    Node* current = list->head;

    while(current){
        Node* next = current->next;
        if(!sorted || current->data.phi_pt_vnd < sorted->data.phi_pt_vnd){
            current->next = sorted;
            sorted = current;
        }
        else{
            Node* temp = sorted;
            while(temp->next && temp->next->data.phi_pt_vnd < current->data.phi_pt_vnd){
                temp = temp->next;
            }
            current->next = temp->next;
            temp->next = current;
        }
        if(!current->next){
            list->tail = current;
        }
        current = next;
    }
    list->head = sorted;
}

// SEARCHING - ALGORITHM
//

//Console, data file setup
int main(){
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    LinkedList list;
    init(&list);
    char filename[50];
    printf("CSV file: ");
    if(scanf("%49s", filename) != 1)
        return 1;
    if(!loadCSV(&list, filename)){
        printf("Failed to load data.\n");
        return 1;
    }

    printf("Loaded %zu records successfully.\n", list.size);

    int choice;
    do {
        printf("2. Insertion Sort (newest first) | 0. Exit\nChoice: ");
        if(scanf("%d", &choice) != 1)
            break;
        switch(choice){
            case 0:
                break;
            case 1:
                //Display
                break;
            case 2:
                InsertionSort(&list);
                if(list.head)
                    printf("Newest: %s | Oldest: %s\n",
                           list.head->data.ngay_ghi_nhan, list.tail->data.ngay_ghi_nhan);
                break;
            case 3:
                //Searching 1
                break;
            case 4:
                //Sorting 2
                break;
            case 5:
                //Searching 2
                break;
            case 6:
                //...
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice != 0);

    freeList(&list);
    return 0;
}
