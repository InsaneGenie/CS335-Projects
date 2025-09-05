#include <iostream>
#include <vector>
#include "Inventory.hpp"
#include <stdexcept>

Inventory::Inventory(const std::vector<std::vector<Item>>& items, Item* equipped){
    inventory_grid_ = items;
    equipped_ = equipped;
    weight_ = 0;
    item_count_ = 0;
    for (const auto& row : inventory_grid_){
        for (const auto& item : row){
            if (item.type_ != ItemType::NONE){
                weight_ += item.weight_;
                item_count_++;
            }
        }
    }
}

Item* Inventory::getEquipped() const{
    return equipped_;                   //returns the itemptr of equipped
}
void Inventory::equip(Item* itemToEquip){
    equipped_ = itemToEquip;
}

void Inventory::discardEquipped(){
    if (getEquipped() != nullptr){
        delete equipped_;
        equipped_ = nullptr;
    }
}
std::vector<std::vector<Item>> Inventory::getItems() const{
    return inventory_grid_;
}
float Inventory::getWeight() const{
    return weight_;
}
size_t Inventory::getCount() const{
    return item_count_;
}

Item Inventory::at(const size_t& row, const size_t& col) const{
    if (row >= inventory_grid_.size()){
        throw std::out_of_range("Index out of bounds");
    } 
    if (col >= inventory_grid_[row].size()){
        throw std::out_of_range("Index out of bounds");
    }
    return inventory_grid_[row][col];
}

bool Inventory::store(const size_t&row, const size_t& col, const Item& pickup){
    if (row >= inventory_grid_.size()){
        throw std::out_of_range("Index out of bounds");
    } 
    if (col >= inventory_grid_[row].size()){
        throw std::out_of_range("Index out of bounds");
    }
    if (inventory_grid_[row][col].type_ != ItemType::NONE){
        return false;
    }
    inventory_grid_[row][col] = pickup;
    weight_ += pickup.weight_;
    item_count_++;
    return true;
}

Inventory::Inventory(const Inventory& rhs){
    inventory_grid_ = rhs.inventory_grid_;
    if (rhs.equipped_){
        equipped_ = new Item(*rhs.equipped_);
    } else {
        equipped_ = nullptr;
    }
    weight_ = rhs.weight_;
    item_count_ = rhs.item_count_;
}

Inventory::Inventory(Inventory&& rhs)
    :inventory_grid_(std::move(rhs.inventory_grid_)),
     equipped_(rhs.equipped_),
     weight_(rhs.weight_),
     item_count_(rhs.item_count_) {

    rhs.equipped_ = nullptr;
    rhs.weight_ = 0;
    rhs.item_count_ = 0;
}
Inventory& Inventory::operator=(const Inventory& rhs){
    if(this != &rhs){
        delete equipped_;

        inventory_grid_ = rhs.inventory_grid_;
        weight_ = rhs.weight_;
        item_count_ = rhs.item_count_;

        if(rhs.equipped_){
            equipped_ = new Item(*rhs.equipped_);
        } else {
            equipped_ = nullptr;
        }
    }
    return *this;
}

Inventory& Inventory::operator=(Inventory&& rhs){
    if (this != &rhs){
        if(equipped_ == rhs.equipped_){
            rhs.equipped_ = nullptr; 
        } else {
            delete equipped_;
        }
        inventory_grid_ = std::move(rhs.inventory_grid_);
        equipped_ = rhs.equipped_;
        weight_ = rhs.weight_;
        item_count_ = rhs.item_count_;

        rhs.equipped_ = nullptr;
        rhs.weight_ = 0;
        rhs.item_count_ = 0;
        rhs.inventory_grid_.clear();
    }
    return *this;
}
Inventory::~Inventory(){
    delete equipped_;
    equipped_ = nullptr;
}