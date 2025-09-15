#include <iostream>
#include <string>
#include <fstream>
#include <cmath>

using namespace std;

//Р­Р»РµРјРµРЅС‚ СЂР°Р·СЂСЏР¶РµРЅРЅРѕР№ РјР°С‚СЂРёС†С‹
struct element {
    float data;//Р—РЅР°С‡РµРЅРёСЏ
    short int column_index;
    short int line_index;
    element* next_column = NULL;//РЈРєР°Р·Р°С‚РµР»СЊ РЅР° СЌР»РµРјРµРЅС‚ РІ СЃР»РµРґСѓСЋС‰РµРј СЃСѓС‰РµСЃС‚РІСѓСЋС‰РµРј СЃС‚РѕР»Р±С†Рµ
    element* next_line = NULL;//РЈРєР°Р·Р°С‚РµР»СЊ РЅР° СЌР»РµРјРµРЅС‚ РІ СЃР»РµРґСѓСЋС‰РµР№ СЃСѓС‰РµСЃС‚РІСѓСЋС‰РµР№ СЃС‚СЂРѕРєРµ
};

//РЎРїРёСЃРѕРє СЃ РёРЅРґРµРєСЃР°РјРё СЃС‚СЂРѕРє/СЃС‚РѕР»Р±С†РѕРІ
struct list1 {
    element* first_element = NULL;
};

//Р Р°Р·СЂСЏР¶С‘РЅРЅР°СЏ РјР°С‚СЂРёС†Р°
struct matrix {
    int element_count = 0;
    short int dimension; //Р Р°Р·РјРµСЂРЅРѕСЃС‚СЊ
    string name = "NONAME"; //РРјСЏ
    list1* line; //РЎС‚СЂРѕРєРё
    list1* column; //РЎС‚РѕР»Р±С†С‹
};

// РёРЅРёС†РёР°Р»РёР·Р°С†РёСЏ РјР°С‚СЂРёС†С‹
matrix* init_matrix(string name, short int deminsion) {
    matrix* m = new matrix;
    m->name = name;
    m->dimension = deminsion;
    m->line = new list1[deminsion];
    m->column = new list1[deminsion];
    return m;
}

// РґРѕР±Р°РІР»РµРЅРёРµ СЌР»РµРјРµРЅС‚Р° РІ РјР°С‚СЂРёС†Сѓ(РєСЂРѕРјРµ РѕР±СЂР°С‚РЅРѕР№ РјР°С‚СЂРёС†С‹ РІ Р»СЋР±РѕРµ РјРµСЃС‚Рѕ)   2 - РѕС€РёР±РєР°, 1 - Р·Р°РјРµРЅР°, 0 - РІСЃС‚Р°РІРєР°
int add_el(matrix* m, short int x, short int y, float d);

//Р’С‹РІРѕРґ РјР°С‚СЂРёС†С‹ РІ РєРѕРЅСЃРѕР»СЊ
void print_matrix(matrix m);

// Р·Р°РїРѕР»РЅРµРЅРёРµ РјР°С‚СЂРёС†С‹ СЃР»СѓС‡Р°Р№РЅС‹Рј РѕР±СЂР°Р·РѕРј РґР»СЏ РЅРµР±РѕР»СЊС€РѕР№ СЂР°Р·РјРµСЂРЅРѕСЃС‚Рё (РїСЂРёРјРµСЂРЅРѕ РґРѕ 100 СЌР»РµРјРµРЅС‚РѕРІ)
matrix* zap_matr_sluch_m10(string name, short int demision, short int ratio);

// Р·Р°РїРѕР»РЅРµРЅРёРµ РјР°С‚СЂРёС†С‹ РІ РєР°Р¶РґРѕР№ СЃС‚СЂРѕРєРµ Р±СѓРґРµС‚ РїРѕ demision/10 РµР»РµРјРµРЅС‚РѕРІ, СЂР°Р±РѕС‚Р°РµС‚ РґР»СЏ РјР°С‚СЂРёС† РѕС‚ 10 РґР»СЏ РјРµРЅСЊС€РёС… РќР• РёСЃРїРѕР»СЊР·РѕРІР°С‚СЊ
matrix* zap_matr_sluch(string name, short int demision, short int ratio);

// Р·Р°РїРѕР»РЅРµРЅРёРµ СЃР»СѓС‡Р°Р№РЅС‹Рј РѕР±СЂР°Р·РѕРј РјР°С‚СЂРёС†С‹
matrix* zap_sm(string name, short int demision, short int ratio);

//РљРѕРїРёСЂРѕРІР°РЅРёРµ РјР°С‚СЂРёС†С‹
matrix* copy_matrix(matrix m);

//РЎСѓРјРјРёСЂРѕРІР°РЅРёРµ РјР°С‚СЂРёС†
//matrix* sum_matrix(matrix m1, matrix m2);

//РџРѕРёСЃРє СЌР»РµРјРЅС‚Р°
element* find_element_in_matrix(matrix& mtx, short int row, short int col);

// СѓРјРЅРѕР¶РµРЅРёРµ РјР°С‚СЂРёС† РєР°Рє РєРѕРјРїРѕР·РёС†РёРё
matrix* mul_matrix(matrix m1, matrix m2);

// СѓРґР°Р»РµРЅРёРµ РјР°С‚СЂРёС†С‹
void delete_matrix(matrix* m);

//РџРѕРёСЃРє РѕРїСЂРµРґРµР»РёС‚РµР»СЏ
float determinant(matrix& mtx);

//РџРѕРёСЃРє СЌР»РµРјРµРЅС‚Р° РІ РјР°С‚СЂРёС†Рµ
element* find_element_in_matrix(matrix& mtx, short int row, short int col);

//РґРѕР±Р°РІР»РµРЅРёРµ РІ РјР°С‚СЂРёС†Сѓ СЌР»РµРјРµРЅС‚РѕРІ (РґР»СЏ РїРѕРёСЃРєР° РѕР±СЂР°С‚РЅРѕР№ РјР°С‚СЂРёС†С‹)
void add_element_to_matrix(matrix& mtx, short int row, short int col, float data);

// Р¤СѓРЅРєС†РёСЏ РґР»СЏ РёРЅРІРµСЂСЃРёРё РјР°С‚СЂРёС†С‹
bool invert_matrix(matrix& mtx, matrix& inverse);

//Р§С‚РµРЅРёРµ РјР°С‚СЂРёС†С‹ РёР· С„Р°Р№Р»Р°
matrix* read_matrix_to_file(string name, const string& filename);

//Р—Р°РїРёСЃСЊ РјР°С‚СЂРёС†С‹ РІ С„Р°Р№Р»
void write_matrix_to_file(matrix m, const string& filename);

void rename_matrix(matrix* matr, string name, short int demension);

void rename_matrix(matrix* matr, string name, short int demension) {
    if (name != "") matr->name = name;  // замена имени
    if (demension != 0 || demension != matr->dimension) {  // изменение размерности
        if (demension > matr->dimension) {  // если новая размерность больше
            list1* l = new list1[demension];  // создание новых массивов столбцов и строк
            list1* c = new list1[demension];
            for (int i = 0; i < matr->dimension; i++) {  // перенос значений
                l[i] = matr->line[i];
                c[i] = matr->column[i];
            }

            matr->dimension = demension;
            delete matr->column;  // удаление старых массивов столбцов и строк
            delete matr->line;
            matr->column = c;  // присваивание новых массивов столбцов и строк
            matr->line = l;
        }
        if (demension < matr->dimension) {  // если новая размерность меньше
            element* iter, * iter1;
            bool t;

            //удаление всех лишних элементов матрицы, которые находятся за пределами новой размерности
            for (int i = 0; i < demension; i++) {
                iter = matr->line[i].first_element;
                t = true;
                while (iter && t) {
                    if (iter->column_index >= demension) t = false;
                    else iter = iter->next_column;
                }
                if (iter) {
                    if (iter == matr->line[i].first_element) {
                        matr->line[i].first_element = NULL;
                    }
                    else {
                        iter1 = matr->line[i].first_element;
                        while (iter1->next_column != iter) iter1 = iter1->next_column;
                        iter1->next_column = NULL;
                    }
                    while (iter) {
                        iter1 = iter;
                        iter = iter->next_column;
                        delete iter1;
                        matr->element_count--;
                    }
                }
            }
            iter = matr->line[demension - 1].first_element;
            while (iter) {
                iter->next_line = NULL;
                iter = iter->next_column;
            }

            for (int i = demension; i < matr->dimension; i++) {
                iter = matr->line[i].first_element;
                while (iter) {
                    iter1 = iter;
                    iter = iter->next_column;
                    delete iter1;
                    matr->element_count--;
                }
            }

            list1* l = new list1[demension];  // удаление старых массивов столбцов и строк
            list1* c = new list1[demension];
            for (int i = 0; i < demension; i++) {
                l[i] = matr->line[i];
                c[i] = matr->line[i];
            }
            delete matr->line;
            delete matr->column;
            matr->column = c;
            matr->line = l;
            matr->dimension = demension;
        }
    }
}






// РґРѕР±Р°РІР»РµРЅРёРµ СЌР»РµРјРµРЅС‚Р° РІ РјР°С‚СЂРёС†Сѓ(РєСЂРѕРјРµ РѕР±СЂР°С‚РЅРѕР№ РјР°С‚СЂРёС†С‹ РІ Р»СЋР±РѕРµ РјРµСЃС‚Рѕ)   2 - РѕС€РёР±РєР°, 1 - Р·Р°РјРµРЅР°, 0 - РІСЃС‚Р°РІРєР°
int add_el(matrix* m, short int x, short int y, float d) {
    // РїСЂРёРІРµРґРµРЅРёРµ РєРѕРѕСЂРґРёРЅР°С‚ Рє РїСЂР°РІРёР»СЊРЅРѕРјСѓ РІРёРґСѓ
    x -= 1;
    y -= 1;
    // РїСЂРѕРІРµСЂРєР° РЅР° РєРѕСЂРµРєС‚РЅРѕСЃС‚СЊ РєРѕРѕСЂРґРёРЅР°С‚
    if (x > m->dimension - 1 || x < 0 || y > m->dimension - 1 || y < 0) return 2;
    // РµСЃР»Рё СЃС‚РѕР»Р±РµС† Рё СЃС‚СЂРѕРєР° РїСѓСЃС‚С‹
    if (m->line[x].first_element == NULL && m->column[y].first_element == NULL) {
        element* el = new element;
        el->data = d;
        el->line_index = x;
        el->column_index = y;
        m->line[x].first_element = el;
        m->column[y].first_element = el;
        m->element_count++;
        return 0;
    }
    // РµСЃР»Рё СЃС‚РѕР»Р±РµС† РїСѓСЃС‚, Р° РІ СЃС‚СЂРѕРєРµ РµСЃС‚СЊ СЌР»РµРјРµРЅС‚С‹
    else if (m->line[x].first_element != NULL && m->column[y].first_element == NULL) {
        element* el = new element;
        el->data = d;
        el->line_index = x;
        el->column_index = y;
        m->column[y].first_element = el;
        bool t = true;
        // РїРѕРёСЃРє РјРµСЃС‚Р° РєСѓРґР° РЅРµРѕР±С…РѕРґРёРјРѕ РІСЃС‚Р°РІРёС‚СЊ СЌР»РµРјРµРЅС‚ РІ СЃС‚СЂРѕРєРµ
        element* iter1 = m->line[x].first_element, * iter2 = m->line[x].first_element;
        while (iter1 != NULL && t) {
            if (iter1->column_index > y) t = false;
            else {
                iter2 = iter1;
                iter1 = iter1->next_column;
            }
        }
        // РµСЃР»Рё РЅР°РґРѕ РІСЃС‚Р°РІРёС‚СЊ СЌР»РµРјРµРЅС‚ РЅР° РјРµСЃС‚Рѕ РїРµСЂРІРѕРіРѕ СЌР»РµРјРµРЅС‚Р° РІ СЃС‚СЂРѕРєРµ
        if (iter1 == iter2) {
            el->next_column = m->line[x].first_element;
            m->line[x].first_element = el;
        }
        else {
            el->next_column = iter2->next_column;
            iter2->next_column = el;
        }
        m->element_count++;
        return 0;
    }
    // РµСЃР»Рё СЃС‚СЂРѕРєР° РїСѓСЃС‚Р°, Р° РІ СЃС‚РѕР»Р±С†Рµ РµСЃС‚СЊ СЌР»РµРјРµРЅС‚С‹
    else if (m->line[x].first_element == NULL && m->column[y].first_element != NULL) {
        element* el = new element;
        el->data = d;
        el->line_index = x;
        el->column_index = y;
        m->line[x].first_element = el;
        bool t = true;
        // РїРѕРёСЃРє РјРµСЃС‚Р° РєСѓРґР° РЅРµРѕР±С…РѕРґРёРјРѕ РІСЃС‚Р°РІРёС‚СЊ СЌР»РµРјРµРЅС‚ РІ СЃС‚РѕР»Р±С†Рµ
        element* iter1 = m->column[y].first_element, * iter2 = m->column[y].first_element;
        while (iter1 != NULL && t) {
            if (iter1->line_index > x) t = false;
            else {
                iter2 = iter1;
                iter1 = iter1->next_line;
            }
        }
        // РµСЃР»Рё РЅР°РґРѕ РІСЃС‚Р°РІРёС‚СЊ СЌР»РµРјРµРЅС‚ РЅР° РјРµСЃС‚Рѕ РїРµСЂРІРѕРіРѕ СЌР»РµРјРµРЅС‚Р° РІ СЃС‚РѕР»Р±С†Рµ
        if (iter1 == iter2) {
            el->next_line = m->column[y].first_element;
            m->column[y].first_element = el;
        }
        else {
            el->next_line = iter2->next_line;
            iter2->next_line = el;
        }
        m->element_count++;
        return 0;
    }
    // РµСЃР»Рё СЃС‚СЂРѕРєР° Рё СЃС‚РѕР»Р±С†С‹ РЅРµ РїСѓСЃС‚С‹
    else {
        bool t = true;
        element* iter1 = m->column[y].first_element, * iter2 = m->column[y].first_element;
        while (iter1 != NULL && t) {
            if (iter1->line_index > x) t = false;
            else {
                iter2 = iter1;
                iter1 = iter1->next_line;
            }
        }
        // РµСЃР»Рё СЌР»РµРјРµРЅС‚ СЃ РґР°РЅРЅС‹РјРё РєРѕРѕСЂРґРёРЅР°С‚Р°РјРё СѓР¶Рµ РµСЃС‚СЊ С‚Рѕ Р·Р°РјРµРЅСЏРµРј РµРіРѕ
        if (iter2->column_index == y && iter2->line_index == x) {
            iter2->data = d;
            return 1;
        }
        // РµСЃР»Рё СЌР»РµРјРµРЅС‚Р° РЅРµ РЅР° РґР°РЅРЅС‹С… РєРѕРѕСЂРґРёРЅР°С‚Р°С… РїСЂРѕРёР·РІРѕРґРёРј РїРѕРёСЃРє РєСѓРґР° РЅР°РґРѕ РµРіРѕ РІСЃС‚Р°РІРёС‚СЊ
        else {
            element* el = new element;
            el->data = d;
            el->line_index = x;
            el->column_index = y;
            // РµСЃР»Рё РЅР°РґРѕ РІСЃС‚Р°РІРёС‚СЊ СЌР»РµРјРµРЅС‚ РЅР° РјРµСЃС‚Рѕ РїРµСЂРІРѕРіРѕ СЌР»РµРјРµРЅС‚Р° РІ СЃС‚РѕР»Р±С†Рµ
            if (iter1 == iter2) {
                el->next_line = m->column[y].first_element;
                m->column[y].first_element = el;
            }
            else {
                el->next_line = iter2->next_line;
                iter2->next_line = el;
            }

            t = true;
            iter1 = m->line[x].first_element, iter2 = m->line[x].first_element;
            while (iter1 != NULL && t) {
                if (iter1->column_index > y) t = false;
                else {
                    iter2 = iter1;
                    iter1 = iter1->next_column;
                }
            }
            // РµСЃР»Рё РЅР°РґРѕ РІСЃС‚Р°РІРёС‚СЊ СЌР»РµРјРµРЅС‚ РЅР° РјРµСЃС‚Рѕ РїРµСЂРІРѕРіРѕ СЌР»РµРјРµРЅС‚Р° РІ СЃС‚СЂРѕРєРµ
            if (iter1 == iter2) {
                el->next_column = m->line[x].first_element;
                m->line[x].first_element = el;
            }
            else {
                el->next_column = iter2->next_column;
                iter2->next_column = el;
            }
            m->element_count++;
            return 0;
        }
    }
}

//Р§С‚РµРЅРёРµ РёР· С„Р°Р№Р»Р°
matrix* read_matrix_to_file(string name, const string& filename) {

    // РћС‚РєСЂС‹РІР°РµРј С„Р°Р№Р» РґР»СЏ Р·Р°РїРёСЃРё
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "РћС€РёР±РєР° РѕС‚РєСЂС‹С‚РёСЏ С„Р°Р№Р»Р°" << endl;
        return 0;
    }

    short int n;
    file >> n;
    float numb;
    matrix* m = init_matrix(name, n);

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            file >> numb;
            if (numb != 0) {
                add_el(m, i+1, j+1, numb);
            }
        }
    }
    file.close();
    return m;
};

//РџСЂРёРІРµРґРµРЅРёРµ Рє РЅСѓР»СЋ
void pr_zero(matrix* matr);

//Р’С‹РІРѕРґ РјР°С‚СЂРёС†С‹ РІ РєРѕРЅСЃРѕР»СЊ
void print_matrix(matrix m) {
    cout << m.name << endl;
    // С†РёРєР» РїРѕ СЃС‚СЂРѕРєР°Рј
    for (int i = 0; i < m.dimension; i++) {
        // РµСЃР»Рё СЃС‚СЂРѕРєР° РїСѓСЃС‚Р°СЏ, РІС‹РІРѕРґРёРј РЅСѓР»Рё
        if (m.line[i].first_element == NULL) {
            for (int j = 0; j < m.dimension; j++) cout << 0 << " ";
            cout << endl;
        }
        // РІС‹РІРѕРґРёРј СЌР»РµРјРµРЅС‚С‹ СЃС‚СЂРѕРєРё Рё РЅСѓР»Рё РјРµР¶РґСѓ РЅРёРјРё, РµСЃР»Рё СЌС‚Рѕ РЅРµРѕР±С…РѕРґРёРјРѕ
        else {
            element* el = m.line[i].first_element;
            int k = 0;
            while (el != NULL) {
                for (; k < el->column_index; k++) cout << 0 << " ";
                k++;
                cout << el->data << " ";
                el = el->next_column;
            }
            for (; k < m.dimension; k++) cout << 0 << " ";
            cout << endl;
        }
    }
    cout << "count = " << m.element_count << endl;
}

void write_matrix_to_file(matrix m, const string& filename) {
    // РћС‚РєСЂС‹РІР°РµРј С„Р°Р№Р» РґР»СЏ Р·Р°РїРёСЃРё
    ofstream file(filename);

    if (!file.is_open()) {
        cout << "РћС€РёР±РєР° РѕС‚РєСЂС‹С‚РёСЏ С„Р°Р№Р»Р°" << endl;
        return;
    }

    file << m.dimension << endl;

    // С†РёРєР» РїРѕ СЃС‚СЂРѕРєР°Рј
    for (int i = 0; i < m.dimension; i++) {
        // РµСЃР»Рё СЃС‚СЂРѕРєР° РїСѓСЃС‚Р°СЏ, Р·Р°РїРёСЃС‹РІР°РµРј РЅСѓР»Рё
        if (m.line[i].first_element == NULL) {
            for (int j = 0; j < m.dimension; j++)
                file << 0 << " ";
            file << endl;
        }
        // Р·Р°РїРёСЃС‹РІР°РµРј СЌР»РµРјРµРЅС‚С‹ СЃС‚СЂРѕРєРё Рё РЅСѓР»Рё РјРµР¶РґСѓ РЅРёРјРё
        else {
            element* el = m.line[i].first_element;
            int k = 0;
            while (el != NULL) {
                for (; k < el->column_index; k++)
                    file << 0 << " ";
                k++;
                file << el->data << " ";
                el = el->next_column;
            }
            for (; k < m.dimension; k++)
                file << 0 << " ";
            file << endl;
        }
    }



    file.close();
}



// Р·Р°РїРѕР»РЅРµРЅРёРµ РјР°С‚СЂРёС†С‹ СЃР»СѓС‡Р°Р№РЅС‹Рј РѕР±СЂР°Р·РѕРј РґР»СЏ РЅРµР±РѕР»СЊС€РѕР№ СЂР°Р·РјРµСЂРЅРѕСЃС‚Рё (РїСЂРёРјРµСЂРЅРѕ РґРѕ 100 СЌР»РµРјРµРЅС‚РѕРІ)
matrix* zap_matr_sluch_m10(string name, short int demision, short int ratio) {
    matrix* m = init_matrix(name, demision);
    short int x, y;
    float d;
    for (int i = 0; i < demision * demision*ratio / 100;) {
        x = rand() % demision + 1;
        y = rand() % demision + 1;
        d = rand() + (float)(rand() + rand()) / 1000000;
        if (add_el(m, x, y, d) == 0) i++;
    }
    return m;
}
struct auxiliary_list
{
    short int idex_el;
    auxiliary_list* next = NULL;
    element* el = NULL;
};
////demision/ratio  РІ РєР°Р¶РґРѕР№ СЃС‚СЂРѕРєРµ Р±СѓРґРµС‚ РїРѕ РµР»РµРјРµРЅС‚РѕРІ, СЂР°Р±РѕС‚Р°РµС‚ РґР»СЏ РјР°С‚СЂРёС† РѕС‚ 100 РґР»СЏ РјРµРЅСЊС€РёС… РќР• РёСЃРїРѕР»СЊР·РѕРІР°С‚СЊ
matrix* zap_matr_sluch(string name, short int demision, short int ratio) {
    matrix* m = init_matrix(name, demision);
    short int x, y;
    float d;
    element* el, * iter = NULL;
    auxiliary_list* elm = new auxiliary_list, * iter_elm, * iter_elm1;
    elm->idex_el = 0;
    iter_elm1 = elm;
    for (int i = 1; i < m->dimension; i++) {
        iter_elm = new auxiliary_list;
        iter_elm->idex_el = i;
        iter_elm1->next = iter_elm;
        iter_elm1 = iter_elm;
    }

    // цикл по строке
    for (int i = 0; i < demision; i++) {
        x = 0;
        iter_elm = elm;
        // вычисление номера столбца для нового элемента
        for (int j = 0; j < int(demision * (((float)ratio) / 100)); j++) {
            y = x + rand() % (int)(((float)demision) / (float)(demision * (((float)ratio) / 100)));
            d = rand() + (float)(rand() + rand()) / 1000000;
            el = new element;
            el->data = d;
            el->line_index = i;
            el->column_index = y;

            while (iter_elm->idex_el != y) iter_elm = iter_elm->next;

            if (iter_elm->el == NULL) {
                m->column[y].first_element = el;
                m->element_count++;
                iter_elm->el = el;
            }
            else {
                iter_elm->el->next_line = el;
                iter_elm->el = el;
                m->element_count++;
            }
            if (x == 0) {
                m->line[i].first_element = el;
                iter = el;
            }
            else {
                iter->next_column = el;
                iter = el;
            }
            x += (int)(((float)demision)/(float)(demision*(((float)ratio)/100)));
        }
    }
    while (m->element_count < int(m->dimension * m->dimension * (((float)ratio) / 100))) {
        add_el(m, rand() % m->dimension + 1, rand() % m->dimension + 1, rand() + (float)(rand() + rand()) / 1000000);
    }

    while (elm) {
        iter_elm = elm;
        elm = elm->next;
        delete iter_elm;
    }
    return m;
}


// Р·Р°РїРѕР»РЅРµРЅРёРµ СЃР»СѓС‡Р°Р№РЅС‹Рј РѕР±СЂР°Р·РѕРј РјР°С‚СЂРёС†С‹
matrix* zap_sm(string name, short int demision, short int ratio) {
    if (demision > 100) {
        return zap_matr_sluch(name, demision, ratio);
    }
    else {
        return zap_matr_sluch_m10(name, demision, ratio);
    }
}

//РљРѕРїРёСЂРѕРІР°РЅРёРµ РјР°С‚СЂРёС†С‹
matrix* copy_matrix(matrix m) {
    matrix* mc = init_matrix("copy_" + m.name, m.dimension);
    mc->element_count = m.element_count;
    element** elm = new element * [m.dimension], * el, * iter = NULL, * iter1;
    // Р·Р°РїРѕР»РЅСЏРµРј NULL-Р°РјРё РґРѕРїРѕР»РЅРёС‚РµР»СЊРЅС‹Р№ РјР°СЃСЃРёРІ
    for (int i = 0; i < m.dimension; i++) elm[i] = NULL;
    // С†РёРєР» РїРѕ СЃС‚СЂРѕРєРµ
    for (int i = 0; i < m.dimension; i++) {
        if (m.line[i].first_element != NULL) {
            iter1 = m.line[i].first_element;
            // РїРµСЂРµР±РёСЂР°РµРј РІСЃРµ СЌР»РµРјРµРЅС‚С‹ РІ СЃС‚СЂРѕРєРµ
            while (iter1 != NULL) {
                el = new element;
                el->data = iter1->data;
                el->column_index = iter1->column_index;
                el->line_index = iter1->line_index;

                if (iter1 == m.line[i].first_element) {
                    mc->line[i].first_element = el;
                    iter = el;
                }
                else {
                    iter->next_column = el;
                    iter = el;
                }

                if (elm[iter1->column_index] == NULL) {
                    mc->column[iter1->column_index].first_element = el;
                    elm[iter1->column_index] = el;
                }
                else {
                    elm[iter1->column_index]->next_line = el;
                    elm[iter1->column_index] = el;
                }

                iter1 = iter1->next_column;
            }
        }
    }
    delete elm;
    return mc;
}

//РЎСѓРјРјРёСЂРѕРІР°РЅРёРµ РјР°С‚СЂРёС†
matrix* sum_matrix(matrix m1, matrix m2) {
    if (m1.dimension != m2.dimension) return NULL;
    matrix* m3 = init_matrix("sum_" + m1.name + "_" + m2.name, m1.dimension);

    element** elm = new element * [m1.dimension], * el, * iter = NULL, * iter1, * iter2;
    // РґРѕРїРѕР»РЅРёС‚РµР»СЊРЅС‹Р№ РјР°СЃСЃРёРІ РґР»СЏ С…СЂР°РЅРµРЅРёСЏ СѓРєР°Р·Р°С‚РµР»РµР№ РЅР° СЌР»РµРјРµРЅС‚С‹ (РґР»СЏ РѕРїС‚РёРјРёР·Р°С†РёРё РґРѕР±Р°РІР»РµРЅРёСЏ РјР°С‚СЂРёС†С‹)
    for (int i = 0; i < m1.dimension; i++) elm[i] = NULL;

    for (int i = 0; i < m3->dimension; i++) {
        iter1 = m1.line[i].first_element;
        iter2 = m2.line[i].first_element;
        float data;
        // РёРґРµРј РїРѕ СЃС‚СЂРѕРєР°Рј РїРѕРєР° РЅРµ Р·Р°РєРѕРЅС‡Р°С‚СЃСЏ СЌР»РµРјРµРЅС‚С‹ РІ РѕРґРЅРѕР№ РёР· СЃС‚СЂРѕРє
        while (iter1 != NULL && iter2 != NULL) {
            // РµСЃР»Рё РёРЅРґРµРєСЃС‹ СЃС‚РѕР»Р±С†РѕРІ СЂР°РІРЅС‹ С‚Рѕ СЃРєР»Р°РґС‹РІР°РµРј Р·РЅР°С‡РµРЅРёСЏ Рё РїРµСЂРµС…РѕРґРёРј Рє СЃР»РµРґСѓСЋС‰РёРј СЌР»РµРјРµРЅС‚Р°Рј
            if (iter1->column_index == iter2->column_index) {
                data = iter1->data + iter2->data;
                if (data != 0) {
                    el = new element;
                    el->data = data;
                    el->line_index = iter1->line_index;
                    el->column_index = iter1->column_index;
                    if (m3->line[i].first_element == NULL) {
                        m3->line[i].first_element = el;
                        iter = el;
                    }
                    else {
                        iter->next_column = el;
                        iter = el;
                    }

                    if (elm[iter1->column_index] == NULL) {
                        m3->column[iter1->column_index].first_element = el;
                        elm[iter1->column_index] = el;
                    }
                    else {
                        elm[iter1->column_index]->next_line = el;
                        elm[iter1->column_index] = el;
                    }
                }
                m3->element_count++;
                iter1 = iter1->next_column;
                iter2 = iter2->next_column;
            }
            // РµСЃР»Рё РёРЅРґРµРєСЃС‹ РЅРµ СЂР°РІРЅС‹, С‚Рѕ РґРѕР±Р°РІР»СЏРµРј РІ СЃС‚СЂРѕРєСѓ СЌР»РµРјРµРЅС‚ СЃ РјРµРЅСЊС€РёРј РёРЅРґРµРєСЃРѕРј Рё РїРµСЂРµС…РѕРґРёРј Рє СЃР»РµРґСѓСЋС‰РµРјСѓ СЌР»РµРјРµРЅС‚Сѓ
            else if (iter1->column_index > iter2->column_index) {
                el = new element;
                el->data = iter2->data;
                el->line_index = iter2->line_index;
                el->column_index = iter2->column_index;
                if (m3->line[i].first_element == NULL) {
                    m3->line[i].first_element = el;
                    iter = el;
                }
                else {
                    iter->next_column = el;
                    iter = el;
                }

                if (elm[iter2->column_index] == NULL) {
                    m3->column[iter2->column_index].first_element = el;
                    elm[iter2->column_index] = el;
                }
                else {
                    elm[iter2->column_index]->next_line = el;
                    elm[iter2->column_index] = el;
                }
                iter2 = iter2->next_column;
                m3->element_count++;
            }
            // РµСЃР»Рё РёРЅРґРµРєСЃС‹ РЅРµ СЂР°РІРЅС‹, С‚Рѕ РґРѕР±Р°РІР»СЏРµРј РІ СЃС‚СЂРѕРєСѓ СЌР»РµРјРµРЅС‚ СЃ РјРµРЅСЊС€РёРј РёРЅРґРµРєСЃРѕРј Рё РїРµСЂРµС…РѕРґРёРј Рє СЃР»РµРґСѓСЋС‰РµРјСѓ СЌР»РµРјРµРЅС‚Сѓ
            else if (iter1->column_index < iter2->column_index) {
                el = new element;
                el->data = iter1->data;
                el->line_index = iter1->line_index;
                el->column_index = iter1->column_index;
                if (m3->line[i].first_element == NULL) {
                    m3->line[i].first_element = el;
                    iter = el;
                }
                else {
                    iter->next_column = el;
                    iter = el;
                }

                if (elm[iter1->column_index] == NULL) {
                    m3->column[iter1->column_index].first_element = el;
                    elm[iter1->column_index] = el;
                }
                else {
                    elm[iter1->column_index]->next_line = el;
                    elm[iter1->column_index] = el;
                }
                iter1 = iter1->next_column;
                m3->element_count++;
            }
        }
        // РµСЃР»Рё РІ РїРµСЂРІРѕР№ СЃС‚СЂРѕРєРµ РѕСЃС‚Р°Р»РёСЃСЊ СЌР»РµРјРµРЅС‚С‹ С‚Рѕ РґРѕР±Р°РІР»СЏРµРј РёС… РІ РєРѕРЅРµС† СЃС‚СЂРѕРєРё
        if (iter1 != NULL) {
            while (iter1 != NULL) {
                el = new element;
                el->data = iter1->data;
                el->line_index = iter1->line_index;
                el->column_index = iter1->column_index;
                if (m3->line[i].first_element == NULL) {
                    m3->line[i].first_element = el;
                    iter = el;
                }
                else {
                    iter->next_column = el;
                    iter = el;
                }

                if (elm[iter1->column_index] == NULL) {
                    m3->column[iter1->column_index].first_element = el;
                    elm[iter1->column_index] = el;
                }
                else {
                    elm[iter1->column_index]->next_line = el;
                    elm[iter1->column_index] = el;
                }
                iter1 = iter1->next_column;
                m3->element_count++;
            }
        }
        // РµСЃР»Рё РІРѕ РІС‚РѕСЂРѕР№ СЃС‚СЂРѕРєРµ РѕСЃС‚Р°Р»РёСЃСЊ СЌР»РµРјРµРЅС‚С‹ С‚Рѕ РґРѕР±Р°РІР»СЏРµРј РёС… РІ РєРѕРЅРµС† СЃС‚СЂРѕРєРё
        if (iter2 != NULL) {
            while (iter2 != NULL) {
                el = new element;
                el->data = iter2->data;
                el->line_index = iter2->line_index;
                el->column_index = iter2->column_index;
                if (m3->line[i].first_element == NULL) {
                    m3->line[i].first_element = el;
                    iter = el;
                }
                else {
                    iter->next_column = el;
                    iter = el;
                }

                if (elm[iter2->column_index] == NULL) {
                    m3->column[iter2->column_index].first_element = el;
                    elm[iter2->column_index] = el;
                }
                else {
                    elm[iter2->column_index]->next_line = el;
                    elm[iter2->column_index] = el;
                }
                iter2 = iter2->next_column;
                m3->element_count++;
            }
        }
    }
    delete elm;
    return m3;
}

// СѓРјРЅРѕР¶РµРЅРёРµ РјР°С‚СЂРёС† РєР°Рє РєРѕРјРїРѕР·РёС†РёРё
matrix* mul_matrix(matrix m1, matrix m2) {
    if (m1.dimension != m2.dimension) return NULL;

    matrix* m3 = init_matrix("mul_" + m1.name + "_" + m2.name, m1.dimension);

    element** elm = new element * [m1.dimension], * iter = NULL, * iter1, * iter2, * el;
    // РґРѕРїРѕР»РЅРёС‚РµР»СЊРЅС‹Р№ РјР°СЃСЃРёРІ РґР»СЏ С…СЂР°РЅРµРЅРёСЏ СѓРєР°Р·Р°С‚РµР»РµР№ РЅР° СЌР»РµРјРµРЅС‚С‹ (РґР»СЏ РѕРїС‚РёРјРёР·Р°С†РёРё РґРѕР±Р°РІР»РµРЅРёСЏ РјР°С‚СЂРёС†С‹)
    for (int i = 0; i < m1.dimension; i++) elm[i] = NULL;
    // РјР°СЃСЃРёРІ РґР»СЏ С…СЂР°РЅРµРЅРёСЏ Р·РЅР°С‡РµРЅРёР№ РЅРѕРІРѕР№ РјР°С‚СЂРёС†С‹ (РїРѕСЃР»Рµ РєР°Р¶РґРѕРіРѕ РїСЂРѕС…РѕРґР° С†РёРєР»Р° РІ РјР°СЃСЃРёРІРµ С…СЂР°РЅРёС‚СЃСЏ РЅРѕРІС‹Р№ СЃС‚РѕР»Р±РµС† РјР°С‚СЂРёС†С‹)
    float* mas = new float[m1.dimension];
    for (int i = 0; i < m1.dimension; i++) mas[i] = 0;
    cout << endl;
    int n = m1.dimension / 100;
    if (n == 0) n = 1;
    for (int i = 0; i < m2.dimension; i++) {
        if (m2.column[i].first_element != NULL) {
            iter1 = m2.column[i].first_element;
            // СѓРјРЅРѕР¶РµРЅРёРµ СЃС‚РѕР»Р±С†Р° РІС‚РѕСЂРѕР№ РјР°С‚СЂРёС†С‹ РЅР° СЃС‚РѕР»Р±С†С‹ РїРµСЂРІРѕР№ РјР°С‚СЂРёС†С‹ (СЃРїРѕСЃРѕР± СѓРјРЅРѕР¶РµРЅРёСЏ РєРѕРјРїРѕР·РёС†РёРё)
            while (iter1 != NULL) {
                iter2 = m1.column[iter1->line_index].first_element;
                while (iter2 != NULL) {
                    mas[iter2->line_index] += iter2->data * iter1->data;
                    iter2 = iter2->next_line;
                }
                iter1 = iter1->next_line;
            }
            // РґРѕР±Р°РІР»РµРЅРёРµ РІ РјР°С‚СЂРёС†Сѓ РЅРѕРІРѕРіРѕ СЃС‚РѕР»Р±С†Р° СЌР»РµРјРµРЅС‚РѕРІ
            for (int j = 0; j < m1.dimension; j++) {
                if (mas[j] != 0) {
                    el = new element;
                    el->data = mas[j];
                    el->column_index = i;
                    el->line_index = j;
                    m3->element_count++;
                    mas[j] = 0;
                    if (elm[j] == NULL) {
                        m3->line[j].first_element = el;
                        elm[j] = el;
                    }
                    else {
                        elm[j]->next_column = el;
                        elm[j] = el;
                    }
                    if (m3->column[i].first_element == NULL) {
                        m3->column[i].first_element = el;
                        iter = el;
                    }
                    else {
                        iter->next_line = el;
                        iter = el;
                    }
                }
            }

        }
    }
    delete elm;
    delete mas;
    cout << endl;
    return m3;
}

// СѓРґР°Р»РµРЅРёРµ РјР°С‚СЂРёС†С‹
void delete_matrix(matrix* m) {
    element* iter1 = NULL, * iter2 = NULL;
    for (int i = 0; i < m->dimension; i++) {
        iter1 = m->line[i].first_element;
        while (iter1 != NULL) {
            iter2 = iter1->next_column;
            delete iter1;
            iter1 = iter2;
        }
    }
    delete m->line;
    delete m->column;
    delete m;
}

//РџРѕРёСЃРє РѕРїСЂРµРґРµР»РёС‚РµР»СЏ (РЅСѓР¶РЅРѕ РїРѕРґРѕРІР°С‚СЊ СЃРєРѕРїРёСЂРѕРІР°РЅРЅСѓСЋ РјР°С‚СЂРёС†Сѓ, С‚.Рє. РІ С„СѓРЅРєС†РёРё РѕРЅР° РїСЂРµРѕР±СЂР°Р·СѓРµС‚СЃСЏ)
float determinant(matrix& mtx) {
    const float eps = 1e-9;
    int n = mtx.dimension;
    int swap_count = 0;

    // РћСЃРЅРѕРІРЅРѕР№ С†РёРєР» РґР»СЏ РѕР±СЂР°Р±РѕС‚РєРё РєР°Р¶РґРѕР№ СЃС‚СЂРѕРєРё
    for (int i = 0; i < n; ++i) {
        element* pivot_elem = find_element_in_matrix(mtx, i, i);

        // Р•СЃР»Рё РѕРїРѕСЂРЅС‹Р№ СЌР»РµРјРµРЅС‚ РѕС‚СЃСѓС‚СЃС‚РІСѓРµС‚ РёР»Рё Р±Р»РёР·РѕРє Рє РЅСѓР»СЋ
        if (!pivot_elem || fabs(pivot_elem->data) < eps) {
            int swap_row = -1;
            // РџРѕРёСЃРє СЃС‚СЂРѕРєРё РґР»СЏ РїРµСЂРµСЃС‚Р°РЅРѕРІРєРё
            for (int k = i + 1; k < n; ++k) {
                element* elem = find_element_in_matrix(mtx, k, i);
                if (elem && fabs(elem->data) > eps) {
                    swap_row = k;
                    break;
                }
            }
            // Р•СЃР»Рё РїРѕРґС…РѕРґСЏС‰Р°СЏ СЃС‚СЂРѕРєР° РЅРµ РЅР°Р№РґРµРЅР°, РѕРїСЂРµРґРµР»РёС‚РµР»СЊ СЂР°РІРµРЅ 0
            if (swap_row == -1)
                return 0.0f;

            // РџРµСЂРµСЃС‚Р°РЅРѕРІРєР° С‚РµРєСѓС‰РµР№ СЃС‚СЂРѕРєРё СЃ РЅР°Р№РґРµРЅРЅРѕР№
            swap(mtx.line[i], mtx.line[swap_row]);
            ++swap_count;
            pivot_elem = find_element_in_matrix(mtx, i, i);
        }

        // РћР±РЅСѓР»СЏРµРј СЌР»РµРјРµРЅС‚С‹ РЅРёР¶Рµ РѕРїРѕСЂРЅРѕРіРѕ
        for (int j = i + 1; j < n; ++j) {
            element* target_elem = find_element_in_matrix(mtx, j, i);
            // Р•СЃР»Рё С†РµР»РµРІРѕР№ СЌР»РµРјРµРЅС‚ СЃСѓС‰РµСЃС‚РІСѓРµС‚ Рё РЅРµ Р±Р»РёР·РѕРє Рє РЅСѓР»СЋ
            if (target_elem && fabs(target_elem->data) > eps) {
                float multiplier = target_elem->data / pivot_elem->data;
                element* current = mtx.line[j].first_element;
                // РћР± РѕР±РЅРѕРІР»РµРЅРёРё РґР°РЅРЅС‹С… СЌР»РµРјРµРЅС‚РѕРІ СЃС‚СЂРѕРєРё
                while (current) {
                    element* pivot_line_elem = find_element_in_matrix(mtx, i, current->column_index);
                    if (pivot_line_elem) {
                        current->data -= multiplier * pivot_line_elem->data;
                        // Р•СЃР»Рё Р·РЅР°С‡РµРЅРёРµ СЃС‚Р°Р»Рѕ Р±Р»РёР·РєРёРј Рє РЅСѓР»СЋ, СѓСЃС‚Р°РЅР°РІР»РёРІР°РµРј РµРіРѕ СЂР°РІРЅС‹Рј РЅСѓР»СЋ
                        if (fabs(current->data) < eps) {
                            current->data = 0.0f;
                        }
                    }
                    current = current->next_column;
                }
            }
        }
    }

    float det = 1.0f;
    // РЈРјРЅРѕР¶РµРЅРёРµ РІСЃРµС… РґРёР°РіРѕРЅР°Р»СЊРЅС‹С… СЌР»РµРјРµРЅС‚РѕРІ РґР»СЏ РІС‹С‡РёСЃР»РµРЅРёСЏ РѕРїСЂРµРґРµР»РёС‚РµР»СЏ
    for (int i = 0; i < n; ++i) {
        element* diag_elem = find_element_in_matrix(mtx, i, i);
        // Р•СЃР»Рё СЌР»РµРјРµРЅС‚ СЃСѓС‰РµСЃС‚РІСѓРµС‚, СѓРјРЅРѕР¶Р°РµРј РµРіРѕ РЅР° РѕРїСЂРµРґРµР»РёС‚РµР»СЊ
        if (diag_elem) {
            det *= diag_elem->data;
        }
        else {
            return 0.0f;
        }
    }

    // РљРѕСЂСЂРµРєС†РёСЏ Р·РЅР°РєР° РѕРїСЂРµРґРµР»РёС‚РµР»СЏ РІ Р·Р°РІРёСЃРёРјРѕСЃС‚Рё РѕС‚ РєРѕР»РёС‡РµСЃС‚РІР° РїРµСЂРµСЃС‚Р°РЅРѕРІРѕРє
    if (swap_count % 2 != 0) {
        det = -det;
    }

    return det;
}

//РџРѕРёСЃРє СЌР»РµРјРµРЅС‚Р° РІ РјР°С‚СЂРёС†Рµ
element* find_element_in_matrix(matrix& mtx, short int row, short int col) {
    element* elem = mtx.line[row].first_element;
    while (elem != NULL) {
        if (elem->column_index == col) {
            return elem;
        }
        elem = elem->next_column;
    }
    return NULL;
}*/

//РґРѕР±Р°РІР»РµРЅРёРµ РІ РјР°С‚СЂРёС†Сѓ СЌР»РµРјРµРЅС‚РѕРІ (РґР»СЏ РїРѕРёСЃРєР° РѕР±СЂР°С‚РЅРѕР№ РјР°С‚СЂРёС†С‹)
/*void add_element_to_matrix(matrix& mtx, short int row, short int col, float data) {
    element* new_elem = new element{ data, col, row, NULL, NULL };

    // Р”РѕР±Р°РІР»РµРЅРёРµ РІ СЃС‚СЂРѕРєСѓ
    if (mtx.line[row].first_element == NULL) {
        mtx.line[row].first_element = new_elem;
    }
    else {
        element* current = mtx.line[row].first_element;
        while (current->next_column != NULL) {
            current = current->next_column;
        }
        current->next_column = new_elem;
    }

    // Р”РѕР±Р°РІР»РµРЅРёРµ РІ СЃС‚РѕР»Р±РµС†
    if (mtx.column[col].first_element == NULL) {
        mtx.column[col].first_element = new_elem;
    }
    else {
        element* current = mtx.column[col].first_element;
        while (current->next_line != NULL) {
            current = current->next_line;
        }
        current->next_line = new_elem;
    }
}

// Р¤СѓРЅРєС†РёСЏ РґР»СЏ РёРЅРІРµСЂСЃРёРё РјР°С‚СЂРёС†С‹
bool invert_matrix(matrix& mtx, matrix& inverse) {
    const float eps = 1e-9;
    int n = mtx.dimension;

    // РЎРѕР·РґР°РµРј СЂР°СЃС€РёСЂРµРЅРЅСѓСЋ РјР°С‚СЂРёС†Сѓ (mtx | I)
    matrix aug;
    aug.dimension = n;
    aug.line = new list1[n];
    aug.column = new list1[2 * n];

    // Р—Р°РїРѕР»РЅСЏРµРј СЂР°СЃС€РёСЂРµРЅРЅСѓСЋ РјР°С‚СЂРёС†Сѓ
    for (int i = 0; i < n; ++i) {
        // РљРѕРїРёСЂСѓРµРј СЌР»РµРјРµРЅС‚С‹ РёСЃС…РѕРґРЅРѕР№ РјР°С‚СЂРёС†С‹
        element* elem = mtx.line[i].first_element;
        while (elem != NULL) {
            add_element_to_matrix(aug, i, elem->column_index, elem->data);
            elem = elem->next_column;
        }
        // Р”РѕР±Р°РІР»СЏРµРј РµРґРёРЅРёС‡РЅС‹Р№ СЃС‚РѕР»Р±РµС†
        for (int j = 0; j < n; ++j) {
            add_element_to_matrix(aug, i, j + n, (j == i) ? 1.0f : 0.0f);
        }
    }

    // РџСЂРёРІРµРґРµРЅРёРµ Рє С‚СЂРµСѓРіРѕР»СЊРЅРѕРјСѓ РІРёРґСѓ
    for (int i = 0; i < n; ++i) {
        element* pivot_elem = find_element_in_matrix(aug, i, i);
        if (!pivot_elem || fabs(pivot_elem->data) < eps) {
            // РџС‹С‚Р°РµРјСЃСЏ РЅР°Р№С‚Рё РЅРµРЅСѓР»РµРІРѕР№ СЌР»РµРјРµРЅС‚ РґР»СЏ РїРµСЂРµСЃС‚Р°РЅРѕРІРєРё
            int swap_row = -1;
            for (int k = i + 1; k < n; ++k) {
                element* elem = find_element_in_matrix(aug, k, i);
                if (elem && fabs(elem->data) > eps) {
                    swap_row = k;
                    break;
                }
            }

            if (swap_row == -1) {
                // РќРµРІРѕР·РјРѕР¶РЅРѕ РЅР°Р№С‚Рё РЅРµРЅСѓР»РµРІРѕР№ СЌР»РµРјРµРЅС‚, Р·РЅР°С‡РёС‚, РјР°С‚СЂРёС†Р° РІС‹СЂРѕР¶РґРµРЅР°
                return false;
            }

            // РњРµРЅСЏРµРј РјРµСЃС‚Р°РјРё СЃС‚СЂРѕРєРё
            swap(aug.line[i], aug.line[swap_row]);
        }

        // РќРѕСЂРјР°Р»РёР·СѓРµРј СЃС‚СЂРѕРєСѓ (РґРµР»РёРј РЅР° РІРµРґСѓС‰РёР№ СЌР»РµРјРµРЅС‚)
        pivot_elem = find_element_in_matrix(aug, i, i);
        float pivot_value = pivot_elem->data;

        // РќРѕСЂРјР°Р»РёР·Р°С†РёСЏ СЃС‚СЂРѕРєРё
        element* current = aug.line[i].first_element;
        while (current != NULL) {
            current->data /= pivot_value;
            current = current->next_column;
        }

        // РћР±РЅСѓР»РµРЅРёРµ РІСЃРµС… СЌР»РµРјРµРЅС‚РѕРІ РІ С‚РµРєСѓС‰РµРј СЃС‚РѕР»Р±С†Рµ РґР»СЏ РѕСЃС‚Р°Р»СЊРЅС‹С… СЃС‚СЂРѕРє
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;

            element* target_elem = find_element_in_matrix(aug, j, i);
            if (target_elem) {
                float factor = target_elem->data;
                element* curr_inner = aug.line[j].first_element;
                element* curr_outer = aug.line[i].first_element;

                // РћР±РЅРѕРІР»СЏРµРј СЃС‚СЂРѕРєСѓ j
                while (curr_inner != NULL) {
                    if (curr_outer) {
                        curr_inner->data -= factor * curr_outer->data;
                    }
                    curr_inner = curr_inner->next_column;
                    curr_outer = curr_outer->next_column;
                }
            }
        }
    }

    // Р—Р°РїРёСЃСЊ РїРѕР»СѓС‡РµРЅРЅРѕР№ РѕР±СЂР°С‚РЅРѕР№ РјР°С‚СЂРёС†С‹
    inverse.dimension = n;
    inverse.line = new list1[n];
    inverse.column = new list1[n];

    for (int i = 0; i < n; ++i) {
        for (int j = n; j < 2 * n; ++j) { // РћР±СЂР°С‚РЅР°СЏ С‡Р°СЃС‚СЊ
            element* elem = find_element_in_matrix(aug, i, j);
            if (elem) {
                add_element_to_matrix(inverse, i, j - n, elem->data);
            }
        }
    }

    // РћС‡РёСЃС‚РєР° РІСЃРїРѕРјРѕРіР°С‚РµР»СЊРЅРѕР№ РјР°С‚СЂРёС†С‹
    for (int i = 0; i < aug.dimension; ++i) {
        element* current = aug.line[i].first_element;
        while (current) {
            element* next = current->next_column;
            delete current;
            current = next;
        }
    }
    delete[] aug.line;
    delete[] aug.column;

    return true;
}

//РџСЂРёРІРµРґРµРЅРёРµ Рє РЅСѓР»СЋ
void pr_zero(matrix* matr) {
    element* iter;
    for (int i = 0; i < matr->dimension; i++) {
        iter = matr->line[i].first_element;
        while (iter) {
            if ((iter->data < 0.01 && iter->data > 0) || (iter->data > -0.01 && iter->data < 0)) {
                iter->data = 0;
                matr->element_count--;
            }
            iter = iter->next_column;
        }
    }
}


int main()
{
    setlocale(0, "rus");
}
