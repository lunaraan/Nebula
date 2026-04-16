//
// Created by Danac on 07/13/2025.
//

#pragma once

namespace Nebula {
    class Response {
    public:
        explicit Response(const char& value) : m_value(value) {}

        [[nodiscard]] bool HasValue() const;
        [[nodiscard]] char Value() const;
    private:
        char m_value;
    };
}
