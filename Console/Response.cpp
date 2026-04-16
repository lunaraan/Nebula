//
// Created by Danac on 07/13/2025.
//

#include "Response.h"

#include <cctype>

namespace Nebula {
    bool Response::HasValue() const {
        return !std::isspace(m_value) && m_value != '\0';
    }

    char Response::Value() const {
        return m_value;
    }
}
