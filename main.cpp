#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QDebug>
#include <QLineEdit>
#include <QGridLayout>
#include <vector>
#include <fstream>
#include <QScrollArea>

#include "polynom.h"
#include "list_of_polynoms.h"
#include "in_out.h"

void clearGridLayout(QGridLayout* layout) {
    if (!layout) return;

    QLayoutItem* item;
    while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget()) {
            delete item->widget();
        }
        delete item;
    }
}

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    QWidget window;
    window.resize(800, 500);
    QHBoxLayout *layout = new QHBoxLayout(&window);
    QVBoxLayout *operations = new QVBoxLayout();

    QScrollArea *scroll_area = new QScrollArea();
    scroll_area->setWidgetResizable(true);

    QWidget *scroll_content = new QWidget();
    QGridLayout *list_base = new QGridLayout(scroll_content);
    list_base->setAlignment(Qt::AlignTop);

    scroll_area->setWidget(scroll_content);

    layout->addWidget(scroll_area);
    layout->addLayout(operations);


    QHBoxLayout *delete_polynom_operation = new QHBoxLayout();
    QHBoxLayout *add_polynom_operation = new QHBoxLayout();
    QHBoxLayout *get_point_operation = new QHBoxLayout();
    QHBoxLayout *compare_operation = new QHBoxLayout();
    QHBoxLayout *sum_operation = new QHBoxLayout();
    QHBoxLayout *multiply_operation = new QHBoxLayout();
    QHBoxLayout *derivitate_operation = new QHBoxLayout();
    QHBoxLayout *division_operation = new QHBoxLayout();
    QHBoxLayout *get_roots_operation = new QHBoxLayout();
    QHBoxLayout *load_operation = new QHBoxLayout();
    QHBoxLayout *save_operation = new QHBoxLayout();
    QHBoxLayout *result_window = new QHBoxLayout();
    QHBoxLayout *error_message = new QHBoxLayout();


    operations->addLayout(delete_polynom_operation);
    operations->addLayout(add_polynom_operation);
    operations->addLayout(get_point_operation);
    operations->addLayout(compare_operation);
    operations->addLayout(sum_operation);
    operations->addLayout(multiply_operation);
    operations->addLayout(derivitate_operation);
    operations->addLayout(division_operation);
    operations->addLayout(get_roots_operation);
    operations->addLayout(load_operation);
    operations->addLayout(save_operation);
    operations->addLayout(result_window);
    operations->addLayout(error_message);

    QLabel *delete_polynom_name = new QLabel("delete polynom:");
    QLabel *add_polynom_name = new QLabel("add polynom:");
    QLabel *get_point_name = new QLabel("get point:");
    QLabel *compare_name = new QLabel("compare:");
    QLabel *sum_name = new QLabel("sum:");
    QLabel *multiply_name = new QLabel("multiply:");
    QLabel *derivitate_name = new QLabel("derivitate:");
    QLabel *division_name = new QLabel("division:");
    QLabel *get_roots_name = new QLabel("get roots:");
    QLabel *load_name = new QLabel("load:");
    QLabel *save_name = new QLabel("save:");
    QLabel *result_window_name = new QLabel();
    QLabel *error_name = new QLabel();

    delete_polynom_operation->addWidget(delete_polynom_name);
    add_polynom_operation->addWidget(add_polynom_name);
    get_point_operation->addWidget(get_point_name);
    compare_operation->addWidget(compare_name);
    sum_operation->addWidget(sum_name);
    multiply_operation->addWidget(multiply_name);
    derivitate_operation->addWidget(derivitate_name);
    division_operation->addWidget(division_name);
    get_roots_operation->addWidget(get_roots_name);
    load_operation->addWidget(load_name);
    save_operation->addWidget(save_name);
    result_window->addWidget(result_window_name);
    error_message->addWidget(error_name);


    //INPUTS
    QLineEdit *add_polynom_input = new QLineEdit;
    add_polynom_input->setPlaceholderText("Input your polynom");
    add_polynom_operation->addWidget(add_polynom_input);

    QLineEdit *delete_polynom_input = new QLineEdit;
    delete_polynom_input->setPlaceholderText("Input index of polynom");
    delete_polynom_operation->addWidget(delete_polynom_input);

    QLineEdit *get_point_input_number = new QLineEdit, *get_point_input_coordinates = new QLineEdit;
    get_point_input_number->setPlaceholderText("Input index of polynom");
    get_point_input_coordinates->setPlaceholderText("Input coordinates with separated by spaces");
    get_point_operation->addWidget(get_point_input_number);
    get_point_operation->addWidget(get_point_input_coordinates);

    QLineEdit *compare_input = new QLineEdit;
    compare_input->setPlaceholderText("Input indexes of polynoms with separated by spaces");
    compare_operation->addWidget(compare_input);


    QLineEdit *sum_input = new QLineEdit;
    sum_input->setPlaceholderText("Input indexes of polynoms with separated by spaces");
    sum_operation->addWidget(sum_input);

    QLineEdit *multiply_input = new QLineEdit;
    multiply_input->setPlaceholderText("Input indexes of polynoms with separated by spaces");
    multiply_operation->addWidget(multiply_input);

    QLineEdit *derivitate_input_number = new QLineEdit, *derivitate_input_count = new QLineEdit;
    derivitate_input_number->setPlaceholderText("Input index of polynom");
    derivitate_input_count->setPlaceholderText("Input count of takings derivitates and variable separated by spaces");
    derivitate_operation->addWidget(derivitate_input_number);
    derivitate_operation->addWidget(derivitate_input_count);

    QLineEdit *division_input = new QLineEdit;
    division_input->setPlaceholderText("Input indexes of polynoms");
    division_operation->addWidget(division_input);

    QLineEdit *get_roots_input = new QLineEdit;
    get_roots_input->setPlaceholderText("Input index of polynom");
    get_roots_operation->addWidget(get_roots_input);

    QLineEdit *load_input = new QLineEdit;
    load_input->setPlaceholderText("Input file name");
    load_operation->addWidget(load_input);

    QLineEdit *save_input = new QLineEdit;
    save_input->setPlaceholderText("Input file name");
    save_operation->addWidget(save_input);


    //BUTTONS
    QPushButton *add_polynom_button = new QPushButton("Add polynom");
    add_polynom_operation->addWidget(add_polynom_button);

    QPushButton *delete_polynom_button = new QPushButton("Delete polynom");
    delete_polynom_operation->addWidget(delete_polynom_button);

    QPushButton *get_point_show = new QPushButton("Show result");
    get_point_operation->addWidget(get_point_show);

    QPushButton *compare_show = new QPushButton("Show result");
    compare_operation->addWidget(compare_show);

    QPushButton *sum_show = new QPushButton("Show result"), *sum_add = new QPushButton("Show result and add to list");
    sum_operation->addWidget(sum_show);
    sum_operation->addWidget(sum_add);

    QPushButton *multiply_show = new QPushButton("Show result"), *multiply_add = new QPushButton("Show result and add to list");
    multiply_operation->addWidget(multiply_show);
    multiply_operation->addWidget(multiply_add);

    QPushButton *derivitate_show = new QPushButton("Show result"), *derivitate_add = new QPushButton("Show result and add to list");
    derivitate_operation->addWidget(derivitate_show);
    derivitate_operation->addWidget(derivitate_add);

    QPushButton *division_show = new QPushButton("Show result"), *division_add = new QPushButton("Show result and add to list");
    division_operation->addWidget(division_show);
    division_operation->addWidget(division_add);

    QPushButton *get_roots_show = new QPushButton("Show result");
    get_roots_operation->addWidget(get_roots_show);

    QPushButton *load_button = new QPushButton("Load file");
    load_operation->addWidget(load_button);

    QPushButton *save_button = new QPushButton("Save file");
    save_operation->addWidget(save_button);


    auto update_list = [&]() {
        clearGridLayout(list_base);
        node* p = start_node;
        int index = 0;
        while (p != nullptr) {
            string string_polynom = (p->data).to_str();
            if (string_polynom == "")
                string_polynom = "0";
            QLabel *new_polynom = new QLabel(QString::fromStdString(to_string(index + 1) + ": " + string_polynom));
            p->index = index + 1;
            list_base->addWidget(new_polynom, index, 0);
            index++;
            p = p->next;
        }
    };

    //Functions with buttons
    QObject::connect(add_polynom_button, &QPushButton::clicked, [&]() {
        QString q_string_polynom = add_polynom_input->text();
        string string_polynom = q_string_polynom.toStdString();
        try {
            if (string_polynom == "") {
                throw 1;
            }
            string_polynom = del_spaces(string_polynom);

            if (string_polynom == "!") {
                throw 2;
            }

            if (!check_with_DFA(string_polynom)) {
                throw 3;
            }
        } catch(int type) {
            switch(type) {
            case 1:
                error_name->setText("ERROR: Input is empty");
            case 2:
                error_name->setText("ERROR: You entered extra spaces");
            case 3:
                error_name->setText("ERROR: Wrong format of polynom");
            }
            return;
        }

        polynom new_polynom = string_to_polynom(string_polynom);
        add(new_polynom);
        //sort_list();
        update_list();
        error_name->setText("");
        //add_polynom_input->setText("");
    });

    QObject::connect(delete_polynom_button, &QPushButton::clicked, [&]() {
        QString q_string_number = delete_polynom_input->text();
        string string_number = q_string_number.toStdString();
        try {
            if (string_number == "")
                throw 1;
            for (auto c : string_number) {
                if ((c >= '0' && c <= '9') || c == ' ') {
                    continue;
                } else {
                    throw 1;
                }
            }
        } catch (int type) {
            error_name->setText("ERROR: Wrong format of polynom index");
            return;
        }

        vector<string> string_indexes;
        string tmp = "";

        int id;
        try {
            for (auto c : string_number) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        string_indexes.push_back(tmp);
                    }
                    tmp = "";
                } else {
                    tmp += c;
                }
            }

            if (!tmp.empty())
                string_indexes.push_back(tmp);
            tmp = "";

            if (string_indexes.size() != 1) {
                throw 1;
            }

            id = stoi(string_indexes[0]);
            if (id > size_of_list || id <= 0) {
                throw 2;
            }
        } catch(int type) {
            if (type == 1) {
                error_name->setText("ERROR: You entered more than 1 indexes");
            } else {
                error_name->setText("ERROR: You entered wrong index");
            }
            return;
        }

        del(id);
        update_list();
        error_name->setText("");
    });

    QObject::connect(get_point_show, &QPushButton::clicked, [&]() {
        QString q_string_number = get_point_input_number->text();
        string string_number = q_string_number.toStdString();

        vector<string> string_indexes;
        string tmp = "";
        int id;
        try {
            if (string_number == "")
                throw 3;
            for (int i = 0; i < string_number.size(); i++) {
                char c = string_number[i];
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        string_indexes.push_back(tmp);
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 1;
                }
            }


            if (!tmp.empty())
                string_indexes.push_back(tmp);
            tmp = "";

            if (string_indexes.size() != 1) {
                throw 2;
            }

            id = stoi(string_indexes[0]);
            if (id > size_of_list || id <= 0) {
                throw 3;
            }
        } catch (int type) {
            if (type == 1)
                error_name->setText("You entered not valid symbol");
            else if (type == 2)
                error_name->setText("You entered more that 1 index");
            else
                error_name->setText("You entered not valid index");
            return;
        }


        QString q_string_values = get_point_input_coordinates->text();
        string string_values = q_string_values.toStdString();
        if (string_values.empty()) {
            error_name->setText("Wrong format of values");
            return;
        }


        vector<double> values;
        try {
            for (auto c : string_values) {
                if (c == ' ') {
                    if (tmp == "")
                        continue;
                    values.push_back(stod(tmp));
                    tmp = "";
                } else if ((c >= '0' && c <= '9') || c == '.') {
                    tmp += c;
                } else {
                    throw 1;
                }
            }
        } catch (int type) {
            error_name->setText("You entered not valid symbol");
            return;
        }

        if (tmp != "")
            values.push_back(stod(tmp));


        node* p = start_node;
        while (p->index != id) {
            p = p->next;
        }

        if ((p->data).is_zero_variable()) {
            string res = (p->data).to_str();
            if (res == "")
                res = "0";
            result_window_name->setText("Result: " + QString::fromStdString(res));
            error_name->setText("");
            return;
        }

        try {
            if ((p->data).get_variable_count() != values.size()) {
                throw 1;
            }
        } catch (int type) {
            error_name->setText("ERROR: Wrong format of values");
            return;
        }


        double res = (p->data).get_point(values);
        result_window_name->setText("Result: " + QString::fromStdString(to_string(res)));
        error_name->setText("");
    });


    QObject::connect(compare_show, &QPushButton::clicked, [&]() {
        QString q_string_numbers = compare_input->text();
        string string_numbers = q_string_numbers.toStdString();

        vector<int> indexes;
        string tmp = "";
        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }
            indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("ERROR: You entered wrong index");
            } else if (type == 2) {
                error_name->setText("ERROR: You entered not valid symbol");
            } else {
                error_name->setText("ERROR: You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        monomial* m1 = (p->data).start_monomial, *m2 = (q->data).start_monomial;
        while (m1 != nullptr) {
            if (m2 == nullptr) {
                result_window_name->setText("These polynoms are not equal");
                return;
            }
            if (abs(m1->coefficient - m2->coefficient) > 1e-7) {
                result_window_name->setText("These polynoms are not equal");
                return;
            }
            for (int i = 0; i < alphabet_size; i++) {
                if ((m1->powers_of_variables)[i] != (m2->powers_of_variables)[i]) {
                    result_window_name->setText("These polynoms are not equal");
                    return;
                }
            }
            m1 = m1->next;
            m2 = m2->next;
        }


        result_window_name->setText("These polynoms are equal");
        error_name->setText("");
    });


    QObject::connect(sum_show, &QPushButton::clicked, [&]() {
        QString q_string_numbers = sum_input->text();
        string string_numbers = q_string_numbers.toStdString();
        vector<int> indexes;
        string tmp = "";

        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }
            if (tmp != "")
                indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("ERROR: You entered wrong index");
            } else if (type == 2) {
                error_name->setText("ERROR: You entered not valid symbol");
            } else {
                error_name->setText("ERROR: You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        polynom res = (p->data) + (q->data);
        string string_res = res.to_str();
        if (string_res == "")
            string_res = "0";
        result_window_name->setText("Result: " + QString::fromStdString(string_res));
        error_name->setText("");
    });

    QObject::connect(sum_add, &QPushButton::clicked, [&]() {
        QString q_string_numbers = sum_input->text();
        string string_numbers = q_string_numbers.toStdString();
        vector<int> indexes;
        string tmp = "";

        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }

            if (tmp != "")
                indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("ERROR: You entered wrong index");
            } else if (type == 2) {
                error_name->setText("ERROR: You entered not valid symbol");
            } else {
                error_name->setText("ERROR: You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        polynom res = (p->data) + (q->data);
        string string_res = res.to_str();
        if (string_res == "")
            string_res = "0";
        result_window_name->setText("Result: " + QString::fromStdString(string_res));
        error_name->setText("");
        add(res);
        update_list();
    });

    QObject::connect(multiply_show, QPushButton::clicked, [&]() {
        QString q_string_numbers = multiply_input->text();
        string string_numbers = q_string_numbers.toStdString();
        vector<int> indexes;
        string tmp = "";

        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }
            if (tmp != "")
                indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("ERROR: You entered wrong index");
            } else if (type == 2) {
                error_name->setText("ERROR: You entered not valid symbol");
            } else {
                error_name->setText("ERROR: You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        polynom res = (p->data) * (q->data);
        string string_res = res.to_str();
        if (string_res == "")
            string_res = "0";
        result_window_name->setText("Result: " + QString::fromStdString(string_res));
        error_name->setText("");
    });

    QObject::connect(multiply_add, QPushButton::clicked, [&]() {
        QString q_string_numbers = multiply_input->text();
        string string_numbers = q_string_numbers.toStdString();
        vector<int> indexes;
        string tmp = "";

        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }
            if (tmp != "")
                indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("ERROR: You entered wrong index");
            } else if (type == 2) {
                error_name->setText("ERROR: You entered not valid symbol");
            } else {
                error_name->setText("ERROR: You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        polynom res = (p->data) * (q->data);
        string string_res = res.to_str();
        if (string_res == "")
            string_res = "0";
        result_window_name->setText("Result: " + QString::fromStdString(string_res));
        error_name->setText("");
        add(res);
        update_list();
    });

    QObject::connect(derivitate_show, QPushButton::clicked, [&]() {
        QString q_string_number = derivitate_input_number->text();
        string string_number = q_string_number.toStdString();
        vector<string> string_indexes;
        int id;
        string tmp = "";
        try {
            if (string_number == "")
                throw 3;
            for (auto c : string_number) {
                if ((c >= '0' && c <= '9') || c == ' ') {
                    continue;
                } else {
                    throw 1;
                }
            }


            for (auto c : string_number) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        string_indexes.push_back(tmp);
                    }
                    tmp = "";
                } else {
                    tmp += c;
                }
            }

            if (!tmp.empty())
                string_indexes.push_back(tmp);
            tmp = "";

            if (string_indexes.size() != 1) {
                throw 2;
            }

            id = stoi(string_indexes[0]);
            if (id > size_of_list || id <= 0) {
                throw 3;
            }
        } catch (int type) {
            if (type == 1) {
                error_name->setText("You entered not valid symbol");
            } else if (type == 2) {
                error_name->setText("You entered not 1 index");
            } else {
                error_name->setText("You entered wrong index");
            }
            return;
        }

        QString q_string_parameters = derivitate_input_count->text();
        string string_parameters = q_string_parameters.toStdString();
        try {
            if (string_parameters == "")
                throw 1;
            for (auto c : string_parameters) {
                if ((c >= '0' && c <= '9') || c == ' ' || (c >= 'a' && c <= 'z')) {
                    continue;
                } else {
                    throw 1;
                }
            }
        } catch (int type) {
            error_name->setText("ERROR: Wrong format of parameters");
            return;
        }

        vector<int> parameters;
        vector<string> array_string_parameters;
        tmp = "";
        try {
            for (auto c : string_parameters) {
                if (c == ' ') {
                    if (!tmp.empty()) {
                        array_string_parameters.push_back(tmp);
                    }
                    tmp = "";
                } else {
                    tmp += c;
                }
            }

            if (!tmp.empty())
                array_string_parameters.push_back(tmp);

            if (array_string_parameters.size() != 2) {
                throw 1;
            }

            for (auto c : array_string_parameters[0]) {
                if (!(c >= '0' && c <= '9'))
                    throw 1;
            }

            if (array_string_parameters[1].size() != 1)
                throw 1;
            if (array_string_parameters[1][0] < 'a' || array_string_parameters[1][1] > 'z')
                throw 1;
        } catch (int type) {
            error_name->setText("ERROR: Wrong format of parameters");
            return;
        }


        int cnt = stoi(array_string_parameters[0]), variable_number = (array_string_parameters[1][0] - 'a');
        if (variable_number > 25 || variable_number < 0) {
            error_name->setText("You entered not valid number of letter");
            return;
        }
        node* p = start_node;
        polynom res;
        try {
            while (p->index != id) {
                p = p->next;
            }
            res = (p->data).derivative(cnt, variable_number);
        } catch (int type) {
            error_name->setText("You entered not valid number of letter");
            return;
        }

        string string_res = res.to_str();
        if (string_res == "")
            string_res = "0";
        result_window_name->setText("Result: " + QString::fromStdString(string_res));
        error_name->setText("");
    });


    QObject::connect(division_show, QPushButton::clicked, [&]() {
        QString q_string_numbers = division_input->text();
        string string_numbers = q_string_numbers.toStdString();
        vector<int> indexes;
        string tmp = "";

        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }
            if (!tmp.empty())
                indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("You entered wrong index");
            } else if (type == 2) {
                error_name->setText("You entered invalid symbol");
            } else {
                error_name->setText("You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        if ((q->data).start_monomial == nullptr) {
            error_name->setText("You can't choose these polynoms");
            return;
        }

        try {
            if ((p->data).is_one_variable() == 0 || (q->data).is_one_variable() == 0) {
                throw 1;
            }

            if ((p->data).has_same_variable(q->data) == 0) {
                throw 2;
            }
        } catch (int type) {
            if (type == 1) {
                error_name->setText("Polynoms do not have one variable");
            } else {
                error_name->setText("Polynoms have different variables");
            }
            return;
        }

        auto [res, remainder] = (p->data) / (q->data);
        string string_res = res.to_str();
        if (string_res == "") {
            string_res = "0";
        }

        string string_remainder = remainder.to_str();
        if (string_remainder == "") {
            string_remainder = "0";
        }

        result_window_name->setText("Result: " + QString::fromStdString(string_res) + "; " + QString::fromStdString(string_remainder));
        error_name->setText("");
    });

    QObject::connect(derivitate_add, QPushButton::clicked, [&]() {
        QString q_string_number = derivitate_input_number->text();
        string string_number = q_string_number.toStdString();
        vector<string> string_indexes;
        int id;
        string tmp = "";
        try {
            if (string_number == "")
                throw 3;
            for (auto c : string_number) {
                if ((c >= '0' && c <= '9') || c == ' ') {
                    continue;
                } else {
                    throw 1;
                }
            }


            for (auto c : string_number) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        string_indexes.push_back(tmp);
                    }
                    tmp = "";
                } else {
                    tmp += c;
                }
            }

            if (!tmp.empty())
                string_indexes.push_back(tmp);
            tmp = "";

            if (string_indexes.size() != 1) {
                throw 2;
            }

            id = stoi(string_indexes[0]);
            if (id > size_of_list || id <= 0) {
                throw 3;
            }
        } catch (int type) {
            if (type == 1) {
                error_name->setText("You entered not valid symbol");
            } else if (type == 2) {
                error_name->setText("You entered not 1 index");
            } else {
                error_name->setText("You entered wrong index");
            }
            return;
        }

        QString q_string_parameters = derivitate_input_count->text();
        string string_parameters = q_string_parameters.toStdString();
        try {
            if (string_parameters == "")
                throw 1;
            for (auto c : string_parameters) {
                if ((c >= '0' && c <= '9') || c == ' ' || (c >= 'a' && c <= 'z')) {
                    continue;
                } else {
                    throw 1;
                }
            }
        } catch (int type) {
            error_name->setText("ERROR: Wrong format of parameters");
            return;
        }

        vector<int> parameters;
        vector<string> array_string_parameters;
        tmp = "";
        try {
            for (auto c : string_parameters) {
                if (c == ' ') {
                    if (!tmp.empty()) {
                        array_string_parameters.push_back(tmp);
                    }
                    tmp = "";
                } else {
                    tmp += c;
                }
            }

            if (!tmp.empty())
                array_string_parameters.push_back(tmp);

            if (array_string_parameters.size() != 2) {
                throw 1;
            }

            for (auto c : array_string_parameters[0]) {
                if (!(c >= '0' && c <= '9'))
                    throw 1;
            }

            if (array_string_parameters[1].size() != 1)
                throw 1;
            if (array_string_parameters[1][0] < 'a' || array_string_parameters[1][1] > 'z')
                throw 1;
        } catch (int type) {
            error_name->setText("ERROR: Wrong format of parameters");
            return;
        }


        int cnt = stoi(array_string_parameters[0]), variable_number = (array_string_parameters[1][0] - 'a');
        if (variable_number > 25 || variable_number < 0) {
            error_name->setText("You entered not valid number of letter");
            return;
        }
        node* p = start_node;
        polynom res;
        try {
            while (p->index != id) {
                p = p->next;
            }
            res = (p->data).derivative(cnt, variable_number);
        } catch (int type) {
            error_name->setText("You entered not valid number of letter");
            return;
        }

        string string_res = res.to_str();
        if (string_res == "")
            string_res = "0";
        result_window_name->setText("Result: " + QString::fromStdString(string_res));
        error_name->setText("");

        add(res);
        update_list();
    });


    QObject::connect(division_add, QPushButton::clicked, [&]() {
        QString q_string_numbers = division_input->text();
        string string_numbers = q_string_numbers.toStdString();
        vector<int> indexes;
        string tmp = "";

        try {
            if (string_numbers == "")
                throw 1;
            for (auto c : string_numbers) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        if (stoi(tmp) > size_of_list || stoi(tmp) <= 0) {
                            throw 1;
                        }
                        indexes.push_back(stoi(tmp));
                    }
                    tmp = "";
                } else if (c >= '0' && c <= '9'){
                    tmp += c;
                } else {
                    throw 2;
                }
            }

            if (tmp.size() > 0 && (stoi(tmp) > size_of_list || stoi(tmp) <= 0)) {
                throw 3;
            }
            if (!tmp.empty())
                indexes.push_back(stoi(tmp));
            tmp = "";

            if (indexes.size() != 2) {
                throw 4;
            }
        } catch (int type) {
            if (type == 1 || type == 3) {
                error_name->setText("You entered wrong index");
            } else if (type == 2) {
                error_name->setText("You entered invalid symbol");
            } else {
                error_name->setText("You entered not 2 indexes");
            }
            return;
        }

        node* p = start_node;
        while (p->index != indexes[0]) {
            p = p->next;
        }

        node* q = start_node;
        while (q->index != indexes[1]) {
            q = q->next;
        }

        if ((q->data).start_monomial == nullptr) {
            error_name->setText("You can't choose these polynoms");
            return;
        }

        try {
            if ((p->data).is_one_variable() == 0 || (q->data).is_one_variable() == 0) {
                throw 1;
            }

            if ((p->data).has_same_variable(q->data) == 0) {
                throw 2;
            }
        } catch (int type) {
            if (type == 1) {
                error_name->setText("Polynoms do not have one variable");
            } else {
                error_name->setText("Polynoms have different variables");
            }
            return;
        }

        auto [res, remainder] = (p->data) / (q->data);
        string string_res = res.to_str();
        if (string_res == "") {
            string_res = "0";
        }

        string string_remainder = remainder.to_str();
        if (string_remainder == "") {
            string_remainder = "0";
        }

        result_window_name->setText("Result: " + QString::fromStdString(string_res) + "; " + QString::fromStdString(string_remainder));
        error_name->setText("");

        add(res);
        add(remainder);
        update_list();
    });

    QObject::connect(get_roots_show, QPushButton::clicked, [&]() {
        QString q_string_number = get_roots_input->text();
        string string_number = q_string_number.toStdString();
        vector<string> string_indexes;
        int id;
        string tmp = "";
        try {
            if (string_number == "")
                throw 3;
            for (auto c : string_number) {
                if ((c >= '0' && c <= '9') || c == ' ') {
                    continue;
                } else {
                    throw 1;
                }
            }

            for (auto c : string_number) {
                if (c == ' ') {
                    if (tmp.size() > 0) {
                        string_indexes.push_back(tmp);
                    }
                    tmp = "";
                } else {
                    tmp += c;
                }
            }

            if (!tmp.empty())
                string_indexes.push_back(tmp);
            tmp = "";

            if (string_indexes.size() != 1) {
                throw 2;
            }

            id = stoi(string_indexes[0]);
            if (id > size_of_list || id <= 0) {
                throw 3;
            }
        } catch (int type) {
            if (type == 1) {
                error_name->setText("You entered invalid symbol");
            } else if (type == 2) {
                error_name->setText("You entered not 1 index");
            } else {
                error_name->setText("You entered wrong index");
            }
            return;
        }

        node* p = start_node;
        try {
            while (p->index != id) {
                p = p->next;
            }

            if ((p->data).is_one_variable() == 0) {
                throw 1;
            }
        } catch (int type) {
            error_name->setText("Polynom have not 1 variable");
            return;
        }

        vector<int> roots = (p->data).slow_find_roots();
        string ans = "Result: ";
        for (auto root : roots) {
            ans += to_string(root) + "; ";
        }
        result_window_name->setText(QString::fromStdString(ans));
        error_name->setText("");
    });

    QObject::connect(load_button, QPushButton::clicked, [&]() {
        QString q_file_name = load_input->text();
        string file_name = q_file_name.toStdString();
        if (file_name == "") {
            error_name->setText("Wrong file name");
            return;
        }
        ifstream in(file_name);
        if (!in.is_open()) {
            error_name->setText("Such file is not existed or wrong filename");
            return;
        }

        string string_polynom;
        while (getline(in, string_polynom)) {
            if (string_polynom == "") {
                continue;
            }
            string_polynom = del_spaces(string_polynom);

            if (string_polynom == "!") {
                continue;
            }

            if (!check_with_DFA(string_polynom)) {
                continue;
            }

            polynom new_polynom = string_to_polynom(string_polynom);
            add(new_polynom);
        }

        update_list();
        result_window_name->setText("Loaded");
        error_name->setText("");
    });

    QObject::connect(save_button, QPushButton::clicked, [&]() {
        QString q_file_name = save_input->text();
        string file_name = q_file_name.toStdString();
        if (file_name == "") {
            error_name->setText("Wrong file name");
            return;
        }
        ofstream out(file_name);

        node* p = start_node;
        while (p != nullptr) {
            string line = (p->data).to_str();
            if (line == "")
                line = "0";
            out << line << '\n';
            p = p->next;
        }

        result_window_name->setText("Saved");
        error_name->setText("");
    });

    window.show();
    return app.exec();
}
