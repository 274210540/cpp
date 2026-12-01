#ifndef SALES_ITEM_H
#define SALES_ITEM_H

#include <istream>
#include <ostream>
#include <string>

class Sales_item
{
public:
    std::string isbn() const
    {
        return book_no;
    }

    // 调用者先确认两笔记录的 ISBN 相同。
    Sales_item& operator+=(const Sales_item& other)
    {
        units_sold += other.units_sold;
        revenue += other.revenue;
        return *this;
    }

    // 输入：ISBN、售出册数、单价。
    friend std::istream& operator>>(std::istream& in, Sales_item& item)
    {
        double unit_price = 0.0;
        if (in >> item.book_no >> item.units_sold >> unit_price) {
            item.revenue = item.units_sold * unit_price;
        } else {
            item = Sales_item{};
        }
        return in;
    }

    // 输出：ISBN、售出册数、总销售额、平均售价。
    friend std::ostream& operator<<(std::ostream& out, const Sales_item& item)
    {
        double average_price = 0.0;
        if (item.units_sold != 0) {
            average_price = item.revenue / item.units_sold;
        }
        return out << item.book_no << ' ' << item.units_sold << ' '
                   << item.revenue << ' ' << average_price;
    }

private:
    std::string book_no;
    unsigned units_sold = 0;
    double revenue = 0.0;
};

inline Sales_item operator+(Sales_item left, const Sales_item& right)
{
    left += right;
    return left;
}

#endif
