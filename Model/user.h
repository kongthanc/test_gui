#pragma once
#include <string>
#include <iostream>
#include "library_entity.h"
#include "role_permission.h"

class user : public library_entity {
private:
    std::string name;
    std::string password;
    std::string role;
    const role_permission* permission_strategy;; // Con trỏ Đa hình (Strategy Pattern)

    void update_permission_strategy();

public:
    user();
    user(std::string id, std::string name, std::string password, std::string role);
    user(const user& other);
    user& operator=(const user& other);
    virtual ~user() = default;

    std::string get_name() const;
    std::string get_password() const;
    std::string get_role() const;

    void set_name(std::string name);
    void set_password(std::string password);
    void set_role(std::string role);

    //Đa hình (Polymorphic Dispatch)
    bool has_user_management_privilege() const;
    bool can_manage_library() const;            // ← THÊM
    bool can_manage_all_shifts() const;

    // Ghi đè (Override) hàm thuần ảo từ lớp trừu tượng library_entity
    std::string get_entity_type() const override;
    std::string to_record_string() const override;

    friend std::istream& operator>>(std::istream& in, user& u);
    friend std::ostream& operator<<(std::ostream& out, const user& u);
};