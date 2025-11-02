#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define SIZE_all 500000
#define SIZE_stack 50
#define SIZE1_per_element 50000
#define Size_int 100
#define size_son 50

#define max(a,b) ((a)>(b)?(a):(b))

typedef enum color {
    norm = 0, red, blue, green,
} color;

typedef enum direction {
    row = 0, column = 1,
} direction;

typedef enum align {
    A_start = 0, A_center, A_end, A_space_evenly,
} align;

typedef enum justify {
    J_start = 0, J_center, J_end, J_space_evenly,
} justify;

typedef struct {
    color color;
    int em;
    int i;
    int u;
    char *content;
} P;

typedef struct img {
    char *src;
    int width;
    int height;
    color color;
    int em;
    int i;
    int u;
} IMG;

typedef struct Div {
    int w;
    int h;
    direction dir;
    align align_items;
    justify justify_content;
    color color;
    int em;
    int u;
    int i;
} DIV;

typedef struct elem {
    int kind; //1-h,2-p,3-img,4-_div
    P hp;
    IMG img;
    DIV div;
    int self;
    int father;
    int son[size_son];
    int son_w;
    int son_h;
    int blank;
    int count_son;
    int x;
    int y;
    int cmp_x;
    int cmp_y;
} ele;

color Get_color(const char *, int);

int Get_em(const char *, int);

int Get_i(const char *, int);

int Get_u(const char *, int);

void Clean_stack(ele *, int);

void Get_div_wh(int);

void Get_xy(int);

int H(int);

int W(int);

void Print(int, int);

void Hp_string_copy(const char *, int, int);

void Img_copy(IMG, int, int);

int All_temp(int);


char output[10][50];
char *output_character[10][50];
int stack[50];
ele *el;
int top = -1;
int num = -1;
int count_row = 0;

int main() {
    freopen("input.txt", "r", stdin);
    char *input = calloc(SIZE_all, sizeof(char));
    char temp_input;
    int size_input = -1;
    while ((temp_input = getchar()) != EOF) {
        input[++size_input] = temp_input;
    }
    input[++size_input] = '\0';
    memset(output, ' ', 10 * 50);
    //读入，接下来是解析

    el = calloc(SIZE_stack + 1, sizeof(*el));
    count_row = 0;


    for (int i = 0; i <= size_input; i++) {
        if(input[i] == ' '  || input[i] == '\n')
            i++;
        if (input[i] == '<' && input[i + 1] != '/') {
            i = i + 1;
            ++top;

            if (input[i] == 'h' || input[i] == 'p') {
                if (input[i] == 'h')
                    {el[++num].kind = 1;} //h
                else
                    {el[++num].kind = 2;} //p
                stack[top] = num;
                el[num].self = num;
                if (top != 0) {
                    el[num].father = el[stack[top - 1]].self;
                    el[el[num].father].son[++el[el[num].father].count_son] = num;
                } {
                    char *character = calloc(SIZE1_per_element, sizeof(char));
                    int size_character = -1;
                    while (input[++i] != '>') {
                        character[++size_character] = input[i];
                    } {
                        el[num].hp.color = Get_color(character, num);
                        el[num].hp.em = Get_em(character, num);
                        el[num].hp.i = Get_i(character, num);
                        el[num].hp.u = Get_u(character, num);
                    } //获得四个属性
                    free(character);
                    el[num].hp.content = calloc(50, sizeof(char)); //获得内容
                    int size_content = -1;
                    while (input[++i] != '<') {
                        el[num].hp.content[++size_content] = input[i];
                    }
                    // char *content = calloc(SIZE1_per_element, sizeof(char));
                    // strcpy(el[num].hp.content, content);
                    // free(content);
                } //解析h

                char *content = el[num].hp.content;
                if (el[num].kind == 1) {
                    int len = (int) strlen(content);
                    for (int k = 0; k < len; k++) {
                        content[k] = (char) toupper(content[k]);
                    }
                } //h大写化,p不
            }
            if (input[i] == 'i') {
                i = i + 3;
                el[++num].kind = 3;
                stack[top] = num;
                el[num].self = num;
                if (top != 0) {
                    el[num].father = el[stack[top - 1]].self;
                    el[el[num].father].son[++el[el[num].father].count_son] = num;
                }
                char *character = calloc(SIZE1_per_element, sizeof(char)); {
                    int size_character = -1;
                    while (input[++i] != '>') {
                        character[++size_character] = input[i];
                    }
                } //记录所有属性

                {
                    el[num].img.color = Get_color(character, num);
                    el[num].img.em = Get_em(character, num);
                    el[num].img.i = Get_i(character, num);
                    el[num].img.u = Get_u(character, num);
                } //解析继承的属性
                char *pos1;
                if ((pos1 = strstr(character, "src="))) {
                    pos1 = pos1 + 5;
                    el[num].img.src = calloc(SIZE1_per_element, sizeof(char));
                    int img_content_pos = -1;
                    while (*pos1 != '"') {
                        el[num].img.src[++img_content_pos] = *pos1;
                        pos1++;
                    }
                } //记录src

                char *pos2;
                if ((pos2 = strstr(character, "width="))) {
                    pos2 = pos2 + 7;
                    char *width_temp = calloc(Size_int, sizeof(char));
                    int img_width_pos = -1;
                    while (*pos2 != '"') {
                        width_temp[++img_width_pos] = *pos2;
                        pos2++;
                    }
                    el[num].img.width = atoi(width_temp);
                    free(width_temp);
                } //记录 width

                el[num].img.height = (int) strlen(el[num].img.src) / el[num].img.width; //求height

                free(character);
            }
            if (input[i] == 'd') {
                i = i + 2;
                el[++num].kind = 4;
                stack[top] = num;
                el[num].self = num;
                if (top != 0) {
                    el[num].father = el[stack[top - 1]].self;
                    el[el[num].father].son[++el[el[num].father].count_son] = num;
                }
                char *character = calloc(SIZE1_per_element, sizeof(char));
                {int size_character = -1;
                    while (input[++i] != '>') {
                        character[++size_character] = input[i];
                    }
                } //记录所有属性

                {
                    el[num].div.color = Get_color(character, num);
                    el[num].div.em = Get_em(character, num);
                    el[num].div.i = Get_i(character, num);
                    el[num].div.u = Get_u(character, num);
                } //解析继承的属性
                {
                    char *pos3;
                    if ((pos3 = strstr(character, "direction="))) {
                        pos3 = pos3 + 11;
                        char *pos3temp = calloc(Size_int, sizeof(char));
                        int pos3pos = -1;
                        while (*pos3 != '"') {
                            pos3temp[++pos3pos] = *pos3;
                            pos3++;
                        }
                        if (strstr(pos3temp, "row")) {
                            el[num].div.dir = 0;
                        }
                        if (strstr(pos3temp, "column")) {
                            el[num].div.dir = 1;
                        }
                        free(pos3temp);
                    }
                    char *pos4;
                    if ((pos4 = strstr(character, "align-items="))) {
                        pos4 = pos4 + 13;
                        char *pos4temp = calloc(Size_int, sizeof(char));
                        int pos4pos = -1;
                        while (*pos4 != '"') {
                            pos4temp[++pos4pos] = *pos4;
                            pos4++;
                        }
                        if (strstr(pos4temp, "center")) {
                            el[num].div.align_items = 1;
                        }
                        if (strstr(pos4temp, "end")) {
                            el[num].div.align_items = 2;
                        }
                        if (strstr(pos4temp, "space-evenly")) {
                            el[num].div.align_items = 3;
                        }
                        free(pos4temp);
                    }
                    char *pos5;
                    if ((pos5 = strstr(character, "justify-content="))) {
                        pos5 = pos5 + 17;
                        char *pos5temp = calloc(Size_int, sizeof(char));
                        int pos5pos = -1;
                        while (*pos5 != '"') {
                            pos5temp[++pos5pos] = *pos5;
                            pos5++;
                        }
                        if (strstr(pos5temp, "center")) {
                            el[num].div.justify_content = 1;
                        }
                        if (strstr(pos5temp, "end")) {
                            el[num].div.justify_content = 2;
                        }
                        if (strstr(pos5temp, "space-evenly")) {
                            el[num].div.justify_content = 3;
                        }
                        free(pos5temp);
                    }
                } //解析不继承的的属性
                {
                    char *pos1;
                    if ((pos1 = strstr(character, "w="))) {
                        pos1 = pos1 + 3;
                        char *w_temp = calloc(Size_int, sizeof(char));
                        int w_pos = -1;
                        while (*pos1 != '"') {
                            w_temp[++w_pos] = *pos1;
                            pos1++;
                        }
                        el[num].div.w = atoi(w_temp);
                        free(w_temp);
                    }

                    char *pos2;
                    if ((pos2 = strstr(character, "h="))) {
                        pos2 = pos2 + 3;
                        char *h_temp = calloc(Size_int, sizeof(char));
                        int h_pos = -1;
                        while (*pos2 != '"') {
                            h_temp[++h_pos] = *pos2;
                            pos2++;
                        }
                        el[num].div.h = atoi(h_temp);
                        free(h_temp);
                    }
                } //预解析w & h
                free(character);
            }
        } else if (input[i - 1] == '<' && input[i] == '/') {
            if (top == 0) {
                for (int k = num; k >= 0; k--) {
                    Get_div_wh(k);
                }
                for (int k = 0; k <= num; k++) {
                    Get_xy(k);
                }
                int height = H(0);
                count_row += height;
                Print(count_row, count_row + height + 1); //打印不到结束的那一行的

                Clean_stack(el, num);
                num = -1;
            } //如果栈空，直接输出
            stack[top] = 0;
            top--;
            while (input[i - 1] != '>') {
                i++;
            } //处理结束标签
        }
    }
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 50; j++) {
            if (output_character[i][j] != NULL) {
                if (strstr(output_character[i][j], "red"))
                    printf("\033[31m");
                if (strstr(output_character[i][j], "blue"))
                    printf("\033[34m");
                if (strstr(output_character[i][j], "green"))
                    printf("\033[32m");
                if (strstr(output_character[i][j], " em"))
                    printf("\033[1m");
                if (strstr(output_character[i][j], " i"))
                    printf("\033[3m");
                if (strstr(output_character[i][j], " u"))
                    printf("\033[4m");
            }
            printf("%c", output[i][j]);

            if (output_character[i][j] != NULL) {
                if (strstr(output_character[i][j], "back"))
                    printf("\033[0m");
            }
        }
        if (i != 9)
            printf("\n");
    } //最后打印结果
    free(el);
    free(input);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 50; j++) {
            if (output_character[i][j] != NULL)
                free(output_character[i][j]);
        }
    }
    return 0;
}

void Get_xy(int i) {
    int w = W(i);
    int h = H(i);

    if (i == 0)
        el[i].x = 0, el[i].y = count_row;
    else if (el[el[i].father].div.dir == row) {
        {
            if (el[el[i].father].div.justify_content == J_start) {
                el[i].x = el[el[i].father].x;
            } else if (el[el[i].father].div.justify_content == J_center || el[el[i].father].div.justify_content ==
                       J_space_evenly) {
                el[i].x = el[el[i].father].x + (el[el[i].father].div.w - w) / 2;
            } else if (el[el[i].father].div.justify_content == J_end) {
                el[i].x = el[el[i].father].x + (el[el[i].father].div.w - w);
            }
        } //x
        {
            if (el[el[i].father].blank == 0 && el[el[i].father].cmp_y == 0 && el[el[i].father].div.align_items !=
                A_start) {
                if (el[el[i].father].div.align_items == A_center) {
                    el[el[i].father].cmp_y = (el[el[i].father].div.h - el[el[i].father].son_h) / 2;
                } else if (el[el[i].father].div.align_items == A_end) {
                    el[el[i].father].cmp_y = el[el[i].father].div.h - el[el[i].father].son_h;
                } else {
                    el[el[i].father].blank = el[el[i].father].div.h - el[el[i].father].son_h;
                    el[el[i].father].cmp_y = el[el[i].father].blank / (el[el[i].father].count_son + 1);
                }
            }
            if (el[el[i].father].div.align_items == A_space_evenly) {
                el[i].y = el[el[i].father].y + el[el[i].father].cmp_y;
                el[el[i].father].cmp_y += h + el[el[i].father].blank / (el[el[i].father].count_son + 1);
            } else {
                el[i].y = el[el[i].father].y + el[el[i].father].cmp_y;
                el[el[i].father].cmp_y += h;
            }
        } //y
    } else if (el[el[i].father].div.dir == column) {
        {
            if (el[el[i].father].blank == 0 && el[el[i].father].cmp_x == 0 && el[el[i].father].div.justify_content !=
                J_start) {
                if (el[el[i].father].div.justify_content == J_center) {
                    el[el[i].father].cmp_x = (el[el[i].father].div.w - el[el[i].father].son_w) / 2;
                } else if (el[el[i].father].div.justify_content == J_end) {
                    el[el[i].father].cmp_x = el[el[i].father].div.w - el[el[i].father].son_w;
                } else {
                    el[el[i].father].blank = el[el[i].father].div.w - el[el[i].father].son_w;
                    el[el[i].father].cmp_x = el[el[i].father].blank / (el[el[i].father].count_son + 1);
                }
            }
            if (el[el[i].father].div.justify_content == J_space_evenly) {
                el[i].x = el[el[i].father].x + el[el[i].father].cmp_x;
                el[el[i].father].cmp_x += w + el[el[i].father].blank / (el[el[i].father].count_son + 1);
            } else {
                el[i].x = el[el[i].father].x + el[el[i].father].cmp_x;
                el[el[i].father].cmp_x += w;
            }
        } //x
        {
            if (el[el[i].father].div.align_items == A_start) {
                el[i].y = el[el[i].father].y;
            } else if (el[el[i].father].div.align_items == A_center || el[el[i].father].div.align_items == A_space_evenly) {
                el[i].y = el[el[i].father].y + (el[el[i].father].div.h - h) / 2;
            } else if (el[el[i].father].div.align_items == A_end) {
                el[i].y = el[el[i].father].y + el[el[i].father].div.h - h;
            }
        } //y
    }
}

void Print(int start, int end) {
    //start 打； end 不打
    if (num == -1)
        return;
    for (int i = 0; i <= num; i++) {
        if (el[i].kind != 4) {
            int x = el[i].x;
            int y = el[i].y;
            if (el[i].kind == 3) {
                Img_copy(el[i].img, y, x);
            } else {
                Hp_string_copy(el[i].hp.content, y, x);

                int flag = 0;
                flag = (el[i].hp.color + el[i].hp.em + el[i].hp.i + el[i].hp.u) == 0 ? 0 : 1;

                if (output_character[y][x] == NULL && flag == 1)
                    output_character[y][x] = calloc(13, sizeof(char));
                if (el[i].hp.color == red)
                    strcat(output_character[y][x], "red");
                if (el[i].hp.color == blue)
                    strcat(output_character[y][x], "blue");
                if (el[i].hp.color == green)
                    strcat(output_character[y][x], "green");
                if (el[i].hp.em == 1)
                    strcat(output_character[y][x], " em");
                if (el[i].hp.i == 1)
                    strcat(output_character[y][x], " i");
                if (el[i].hp.u == 1)
                    strcat(output_character[y][x], " u");
                if (flag) {
                    if (output_character[y][x + (int) strlen(el[i].hp.content) - 1] == NULL) {
                        output_character[y][x + (int) strlen(el[i].hp.content) - 1] = calloc(13, sizeof(char));
                    }
                    strcat(output_character[y][x + (int) strlen(el[i].hp.content) - 1], "back");
                }
            }
        }
    }
}

void Img_copy(IMG img, int y, int x) {
    int flag = 0;

    for (int k = y; k < y + img.height; k++) {
        if(output_character[k][x] != NULL) {
            if (img.color == red)
                strcat(output_character[k][x], "red"), flag = 1;
            if (img.color == blue)
                strcat(output_character[k][x], "blue"), flag = 1;
            if (img.color == green)
                strcat(output_character[k][x], "green"), flag = 1;
            if (img.em == 1)
                strcat(output_character[k][x], "em"), flag = 1;
            if (img.i == 1)
                strcat(output_character[k][x], "i"), flag = 1;
            if (img.u == 1)
                strcat(output_character[k][x], "u"), flag = 1;
        }
        for (int j = x; j < x + img.width; j++) {
            output[k][j] = img.src[(k - y) * img.width + (j - x)];
        }
        if (flag) {
            strcat(output_character[k + img.width - 1][y], "back"),
                    flag = 0;
        }
    }
}

void Hp_string_copy(const char src[], int y, int x) {
    if (y >= 10 || x >= 50)
        return;
    int i = 0;
    while (src[i] != '\0' && i != 50) {
        output[y][x + i] = src[i];
        i++;
    }
}

void Get_div_wh(int i) {
    if (el[i].kind == 4) {
        {
            for (int k = 1; k <= el[i].count_son; k++) {
                if (el[el[i].son[k]].kind == 4 && el[el[i].son[k]].count_son == 0)
                    continue;
                else
                    el[i].son_w += W(el[i].son[k]);
            }
            for (int k = 1; k <= el[i].count_son; k++) {
                if (el[el[i].son[k]].kind == 4 && el[el[i].son[k]].count_son == 0)
                    continue;
                else
                    el[i].son_h += H(el[i].son[k]);
            }
        }
        if (el[i].div.dir == row) {
            if (el[i].div.w == 0) {
                for (int j = 1; j <= el[i].count_son; j++) {
                    int w1 = W(el[i].son[j]);
                    el[i].div.w = max(el[i].div.w, w1);
                }
            }
            if (el[i].div.h == 0) {
                for (int j = 1; j <= el[i].count_son; j++) {
                    int h1 = H(el[i].son[j]);
                    el[i].div.h += h1;
                }
            }
        } else {
            //column
            if (el[i].div.w == 0) {
                for (int j = 1; j <= el[i].count_son; j++) {
                    int w1 = W(el[i].son[j]);
                    el[i].div.w += w1;
                }
            }
            if (el[i].div.h == 0) {
                for (int j = 1; j <= el[i].count_son; j++) {
                    int h1 = H(el[i].son[j]);
                    el[i].div.h = max(el[i].div.h, h1);
                }
            }
        }
    }
}

void Clean_stack(ele *el, int num) {
    if (el == NULL)
        return;
    for (int i = 0; i <= num; i++) {
        el[i].father = 0;
        el[i].self = 0;
        el[i].x = 0;
        el[i].y = 0;
        el[i].cmp_x = 0;
        el[i].cmp_y = 0;
        el[i].blank = 0;
        el[i].son_h = 0;
        el[i].son_w = 0;
        for (int j = 1; j < el[i].count_son; j++) {
            el[i].son[j] = 0;
        }
        el[i].count_son = 0;
        if (el[i].kind == 1 || el[i].kind == 2) {
            el[i].hp.color = 0;
            el[i].hp.em = 0;
            el[i].hp.i = 0;
            el[i].hp.u = 0;
            el[i].hp.content = NULL;
            if (el[i].hp.content)
                free(el[i].hp.content);
        } else if (el[i].kind == 3) {
            el[i].img.width = 0;
            el[i].img.height = 0;
            el[i].img.color = 0;
            el[i].img.em = 0;
            el[i].img.i = 0;
            el[i].img.u = 0;
            free(el[i].img.src);
        } else {
            el[i].div.w = 0;
            el[i].div.h = 0;
            el[i].div.dir = 0;
            el[i].div.align_items = 0;
            el[i].div.justify_content = 0;
            el[i].div.color = 0;
            el[i].div.em = 0;
            el[i].div.i = 0;
            el[i].div.u = 0;
        }
        el[i].kind = 0;
    }
}

color Get_color(const char *character, int num) {
    if (character != NULL) {
        if (el[num].kind == 1 || el[num].kind == 2) {
            if (strstr(character, "red"))
                el[num].hp.color = 1; //red
            if (strstr(character, "blue"))
                el[num].hp.color = 2; //blue
            if (strstr(character, "green"))
                el[num].hp.color = 3; //green
        } else {
            if (strstr(character, "red"))
                el[num].div.color = 1; //red
            if (strstr(character, "blue"))
                el[num].div.color = 2; //blue
            if (strstr(character, "green"))
                el[num].div.color = 3; //green
        }
    }
    int color;
    if (el[num].kind == 4) {
        color = el[num].div.color;
    } else if (el[num].kind == 1 || el[num].kind == 2) {
        color = el[num].hp.color;
    } else {
        color = 0;
    }

    if (num == 0 || color != 0) {
        return color;
    } else {
        return Get_color(NULL, el[num].father);
    }
}

int Get_em(const char *character, int num) {
    if (character != NULL) {
        if (el[num].kind == 1 || el[num].kind == 2) {
            if (strstr(character, " em"))
                el[num].hp.em = 1;
        } else {
            if (strstr(character, " em"))
                el[num].div.em = 1;
        }
    }
    int em;
    if (el[num].kind == 4) {
        em = el[num].div.em;
    } else if (el[num].kind == 1 || el[num].kind == 2) {
        em = el[num].hp.em;
    } else {
        em = 0;
    }
    if (num == 0 || em != 0) {
        return em;
    } else {
        return Get_em(NULL, el[num].father);
    }
}

int Get_i(const char *character, int num) {
    if (character != NULL) {
        if (el[num].kind == 1 || el[num].kind == 2) {
            if (strstr(character, " i"))
                el[num].hp.i = 1;
        } else {
            if (strstr(character, " i"))
                el[num].div.i = 1;
        }
    }
    int i;
    if (el[num].kind == 4) {
        i = el[num].div.i;
    } else if (el[num].kind == 1 || el[num].kind == 2) {
        i = el[num].hp.i;
    } else {
        i = 0;
    }
    if (num == 0 || i != 0) {
        return i;
    } else {
        return Get_i(NULL, el[num].father);
    }
}

int Get_u(const char *character, int num) {
    if (character != NULL) {
        if (el[num].kind == 1 || el[num].kind == 2) {
            if (strstr(character, " u"))
                el[num].hp.u = 1;
        } else {
            if (strstr(character, " u"))
                el[num].div.u = 1;
        }
    }
    int u;
    if (el[num].kind == 4) {
        u = el[num].div.u;
    } else if (el[num].kind == 1 || el[num].kind == 2) {
        u = el[num].hp.u;
    } else {
        u = 0;
    }
    if (num == 0 || u != 0) {
        return u;
    } else {
        return Get_u(NULL, el[num].father);
    }
}

int W(int i) {
    if (el[i].kind == 4) {
        return el[i].div.w;
    } else if (el[i].kind == 1 || el[i].kind == 2) {
        return (int) strlen(el[i].hp.content);
    } else {
        return el[i].img.width;
    }
}

int H(int i) {
    if (el[i].kind == 4) {
        return el[i].div.h;
    } else if (el[i].kind == 1 || el[i].kind == 2) {
        return 1;
    } else {
        return el[i].img.height;
    }
}//加油
// I think this code is a terminal browser that parses HTML-like input and displays it in a formatted way in the terminal. It handles different elements like headings, paragraphs, images, and divs with various styles and attributes. The output is printed with color and formatting based on the parsed attributes. The code uses dynamic memory allocation to handle the input and output efficiently.