#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_QUESTIONS 10
#define QUESTIONS_PER_GAME 5
#define MAX_NAME_LENGTH 50
#define MAX_QUESTION_LENGTH 256
#define MAX_OPTION_LENGTH 100
#define LEADERBOARD_FILE "leaderboard.txt"

// Struct dinh nghia mot cau hoi
typedef struct {
    char question[MAX_QUESTION_LENGTH];
    char optionA[MAX_OPTION_LENGTH];
    char optionB[MAX_OPTION_LENGTH];
    char optionC[MAX_OPTION_LENGTH];
    char optionD[MAX_OPTION_LENGTH];
    char correctAnswer; // 'A', 'B', 'C', hoac 'D'
} Question;

// Struct luu thong tin nguoi choi
typedef struct {
    char name[MAX_NAME_LENGTH];
    int score;
} Player;

// ==========================================================
// PHAN 1: KHOI TAO NGAN HANG CAU HOI (10 cau trac nghiem)
// ==========================================================

void initializeQuestions(Question questions[]) {
    // Cau 1: Dia ly
    strcpy(questions[0].question, "Thu do cua Viet Nam la?");
    strcpy(questions[0].optionA, "A) Ho Chi Minh");
    strcpy(questions[0].optionB, "B) Ha Noi");
    strcpy(questions[0].optionC, "C) Da Nang");
    strcpy(questions[0].optionD, "D) Hue");
    questions[0].correctAnswer = 'B';

    // Cau 2: Toan hoc
    strcpy(questions[1].question, "2 + 2 = ?");
    strcpy(questions[1].optionA, "A) 3");
    strcpy(questions[1].optionB, "B) 5");
    strcpy(questions[1].optionC, "C) 4");
    strcpy(questions[1].optionD, "D) 6");
    questions[1].correctAnswer = 'C';

    // Cau 3: Dia ly
    strcpy(questions[2].question, "Nuoc nao la quoc gia lon nhat the gioi?");
    strcpy(questions[2].optionA, "A) Canada");
    strcpy(questions[2].optionB, "B) Trung Quoc");
    strcpy(questions[2].optionC, "C) Nga");
    strcpy(questions[2].optionD, "D) USA");
    questions[2].correctAnswer = 'C';

    // Cau 4: Lich su
    strcpy(questions[3].question, "Ai la nguoi phat minh ra bong den?");
    strcpy(questions[3].optionA, "A) Nikola Tesla");
    strcpy(questions[3].optionB, "B) Thomas Edison");
    strcpy(questions[3].optionC, "C) Alexander Graham Bell");
    strcpy(questions[3].optionD, "D) Marie Curie");
    questions[3].correctAnswer = 'B';

    // Cau 5: Zodiac
    strcpy(questions[4].question, "Nguoi sinh nam 1969 thuoc cung Hoang dao nao?");
    strcpy(questions[4].optionA, "A) Bach Duong");
    strcpy(questions[4].optionB, "B) Bo Cap");
    strcpy(questions[4].optionC, "C) Song Tu");
    strcpy(questions[4].optionD, "D) Cu Giai");
    questions[4].correctAnswer = 'D';

    // Cau 6: Khoa hoc
    strcpy(questions[5].question, "Mat Troi quay quanh Trai Dat la dung hay sai?");
    strcpy(questions[5].optionA, "A) Dung");
    strcpy(questions[5].optionB, "B) Sai");
    strcpy(questions[5].optionC, "C) Ca hai deu dung");
    strcpy(questions[5].optionD, "D) Khong chac chan");
    questions[5].correctAnswer = 'B';

    // Cau 7: Dong vat hoc
    strcpy(questions[6].question, "Loai vat nao la dong vat co vu lon nhat?");
    strcpy(questions[6].optionA, "A) Con voi");
    strcpy(questions[6].optionB, "B) Con ca voi xanh");
    strcpy(questions[6].optionC, "C) Con ha ma");
    strcpy(questions[6].optionD, "D) Con te giac");
    questions[6].correctAnswer = 'B';

    // Cau 8: Van hoc
    strcpy(questions[7].question, "Ai la tac gia cua Harry Potter?");
    strcpy(questions[7].optionA, "A) J.R.R. Tolkien");
    strcpy(questions[7].optionB, "B) George R.R. Martin");
    strcpy(questions[7].optionC, "C) J.K. Rowling");
    strcpy(questions[7].optionD, "D) Stephen King");
    questions[7].correctAnswer = 'C';

    // Cau 9: Vat ly
    strcpy(questions[8].question, "Khi hau hanh tinh Sao Hoa la?");
    strcpy(questions[8].optionA, "A) Nong am");
    strcpy(questions[8].optionB, "B) Lanh kho");
    strcpy(questions[8].optionC, "C) Am ap");
    strcpy(questions[8].optionD, "D) Mua nhieu");
    questions[8].correctAnswer = 'B';

    // Cau 10: So hoc
    strcpy(questions[9].question, "So nguyen to dau tien la?");
    strcpy(questions[9].optionA, "A) 0");
    strcpy(questions[9].optionB, "B) 1");
    strcpy(questions[9].optionC, "C) 2");
    strcpy(questions[9].optionD, "D) 3");
    questions[9].correctAnswer = 'C';
}

// ==========================================================
// PHAN 2: CHUC NANG RANDOM (Chon 5 cau ngau nhien tu 10)
// ==========================================================

/**
 * Ham selectRandomQuestions():
 * - Dung rand() de sinh so ngau nhien
 * - Mang used[] danh dau cau da chon (tranh trung)
 * - Lap lai cho den khi chon duoc 5 cau khac nhau
 */
void selectRandomQuestions(int selectedIndices[]) {
    int used[MAX_QUESTIONS] = {0}; // Mang theo doi: 0 = chua chon, 1 = da chon
    for (int i = 0; i < QUESTIONS_PER_GAME; i++) {
        int randomIndex;
        do {
            randomIndex = rand() % MAX_QUESTIONS; // Sinh random tu 0 den 9
        } while (used[randomIndex]); // Neu da chon, chon lai
        used[randomIndex] = 1; // Danh dau la da chon
        selectedIndices[i] = randomIndex;
    }
}

// ==========================================================
// PHAN 3: HOI CAU HOI VA NHAP DAP AN
// ==========================================================

/**
 * Ham displayQuestion():
 * - Hien thi cau hoi thu questionNumber
 * - In cau hoi va 4 lua chon
 */
void displayQuestion(Question q, int questionNumber) {
    printf("\n========== CAU %d/%d ==========\n", questionNumber, QUESTIONS_PER_GAME);
    printf("%s\n", q.question);
    printf("%s\n", q.optionA);
    printf("%s\n", q.optionB);
    printf("%s\n", q.optionC);
    printf("%s\n", q.optionD);
}

/**
 * Ham getPlayerName():
 * - Nhap ten nguoi choi tu nguoi dung
 * - Loai bo ky tu newline bang strcspn()
 */
void getPlayerName(char name[]) {
    printf("\n");
    printf("========================================\n");
    printf("      QUIZ GAME - Tro Choi Q&A\n");
    printf("========================================\n");
    printf("\nNhap ten cua ban: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    // Loai bo ky tu '\n' tu input
    name[strcspn(name, "\n")] = 0;
}

/**
 * Ham playGame():
 * - Choi 5 cau duoc chon ngau nhien
 * - Nguoi choi nhap dap an (A, B, C, D)
 * - Kiem tra dap an va tinh diem (+1 neu dung)
 * - Tra ve tong diem
 */
int playGame(Question questions[], int selectedIndices[]) {
    int score = 0;
    char answer;

    for (int i = 0; i < QUESTIONS_PER_GAME; i++) {
        displayQuestion(questions[selectedIndices[i]], i + 1);
        
        printf("Nhap dap an (A/B/C/D): ");
        scanf(" %c", &answer);
        
        // Chuyen thanh chu hoa de so sanh
        answer = (char)toupper((unsigned char)answer);
        
        if (answer == questions[selectedIndices[i]].correctAnswer) {
            printf("[*] Dung!\n");
            score++;
        } else {
            printf("[X] Sai! Dap an dung la: %c\n", questions[selectedIndices[i]].correctAnswer);
        }
    }

    return score;
}

// ==========================================================
// PHAN 4: LUU DIEM VAO FILE (leaderboard.txt)
// ==========================================================

/**
 * Ham saveScore():
 * - Mo file leaderboard.txt o che do append (them vao cuoi)
 * - Ghi ten + diem so vao file
 * - Kiem tra loi mo file
 */
void saveScore(const char *name, int score) {
    FILE *file = fopen(LEADERBOARD_FILE, "a");
    if (file == NULL) {
        printf("Loi: Khong the mo file %s\n", LEADERBOARD_FILE);
        return;
    }
    fprintf(file, "%s - %d/%d diem\n", name, score, QUESTIONS_PER_GAME);
    fclose(file);
    printf("[*] Ket qua da duoc luu vao file.\n");
}

// ==========================================================
// PHAN 5: HIEN THI BANG XEP HANG
// ==========================================================

/**
 * Ham displayLeaderboard():
 * - Doc file leaderboard.txt
 * - Hien thi danh sach tat ca nguoi choi
 * - Neu file khong ton tai, thong bao chua co ai choi
 */
void displayLeaderboard() {
    FILE *file = fopen(LEADERBOARD_FILE, "r");
    if (file == NULL) {
        printf("\n========================================\n");
        printf("     BANG XEP HANG (Trong)\n");
        printf("========================================\n");
        printf("Chua co ai choi bai quiz nay.\n");
        return;
    }

    printf("\n========================================\n");
    printf("        BANG XEP HANG\n");
    printf("========================================\n");
    
    char line[256];
    int rank = 1;
    while (fgets(line, sizeof(line), file)) {
        printf("%d. %s", rank, line);
        rank++;
    }
    fclose(file);
}

// ==========================================================
// PHAN 6: HAM MAIN - DIEU KHIEN CHUONG TRINH
// ==========================================================

int main() {
    // Khoi tao seed cho ham rand()
    // srand(time(NULL)) dam bao moi lan chay, seed khac nhau
    srand(time(NULL));
    
    Question questions[MAX_QUESTIONS];
    int selectedIndices[QUESTIONS_PER_GAME];
    char playerName[MAX_NAME_LENGTH];
    
    // Buoc 1: Khoi tao ngan hang 10 cau hoi
    initializeQuestions(questions);
    
    // Buoc 2: Nhap ten nguoi choi
    getPlayerName(playerName);
    
    // Buoc 3: Chon 5 cau hoi ngau nhien tu 10 cau
    selectRandomQuestions(selectedIndices);
    
    // Buoc 4: Choi game (nhap dap an, tinh diem)
    int score = playGame(questions, selectedIndices);
    
    // Buoc 5: Hien thi ket qua
    printf("\n========================================\n");
    printf("          KET QUA CUOI CUNG\n");
    printf("========================================\n");
    printf("Ten nguoi choi: %s\n", playerName);
    printf("Diem so: %d/%d (%d%%)\n", score, QUESTIONS_PER_GAME, (score * 100) / QUESTIONS_PER_GAME);
    
    // Buoc 6: Luu ket qua vao file
    saveScore(playerName, score);
    
    // Buoc 7: Hien thi bang xep hang
    displayLeaderboard();
    
    printf("\nCam on da choi! Tam biet!\n\n");
    
    return 0;
}
