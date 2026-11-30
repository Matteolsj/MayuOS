#include <stdint.h>
#include <stdlib.h>
#include "semantic.h"

static SemanticResult semantic_success(int32_t value) {
    SemanticResult result = {
        .status = SEMANTIC_SUCCESS,
        .value = value,
        .location = {0, 0}
    };

    return result;
}

static SemanticResult semantic_error(SemanticStatus status, SourceLocation location) {
    SemanticResult result = {
        .status = status,
        .value = 0,
        .location = location
    };

    return result;
}

static SemanticResult semantic_analyze_node(const AstNode* node) {
    if (node == NULL) {
        const SourceLocation location = {0, 0};

        return semantic_error(SEMANTIC_ERROR_INVALID_AST, location);
    }

    switch (node->type) {
        case AST_INTEGER:
            if (node->data.value > (uintmax_t)INT32_MAX) {
                return semantic_error(SEMANTIC_ERROR_INTEGER_OUT_OF_RANGE, node->location);
            }

            return semantic_success((int32_t)node->data.value);
        case AST_BINARY: {
            const AstNode* left = node->data.binary.left;
            const AstNode* right = node->data.binary.right;

            if (left == NULL || right == NULL) {
                return semantic_error(SEMANTIC_ERROR_INVALID_AST, node->location);
            }

            SemanticResult left_result = semantic_analyze_node(left);

            if (left_result.status != SEMANTIC_SUCCESS) {
                return left_result;
            }

            SemanticResult right_result = semantic_analyze_node(right);

            if (right_result.status != SEMANTIC_SUCCESS) {
                return right_result;
            }

            int64_t value;

            switch (node->data.binary.op) {
                case AST_OP_ADD:
                    value = (int64_t)left_result.value + right_result.value;
                    break;
                case AST_OP_SUBTRACT:
                    value = (int64_t)left_result.value - right_result.value;
                    break;
                case AST_OP_MULTIPLY:
                    value = (int64_t)left_result.value * right_result.value;
                    break;
                case AST_OP_DIVIDE:
                    if (right_result.value == 0) {
                        return semantic_error(SEMANTIC_ERROR_DIVISION_BY_ZERO, node->location);
                    }
                    value = (int64_t)left_result.value / right_result.value;
                    break;
                default:
                    return semantic_error(SEMANTIC_ERROR_INVALID_AST, node->location);
            }

            if (value < INT32_MIN || value > INT32_MAX) {
                return semantic_error(SEMANTIC_ERROR_ARITHMETIC_OVERFLOW, node->location);
            }

            return semantic_success((int32_t)value);
        }
        case AST_UNARY: {
            const AstNode* operand = node->data.unary.operand;

            if (operand == NULL) {
                return semantic_error(SEMANTIC_ERROR_INVALID_AST, node->location);
            }

            if (node->data.unary.op == AST_UNARY_OP_NEGATE &&
                operand->type == AST_INTEGER &&
                operand->data.value == (uintmax_t)INT32_MAX + 1) {
                return semantic_success(INT32_MIN);
            }

            SemanticResult operand_result = semantic_analyze_node(operand);

            if (operand_result.status != SEMANTIC_SUCCESS) {
                return operand_result;
            }

            switch (node->data.unary.op){
                case AST_UNARY_OP_PLUS:
                    return operand_result;

                case AST_UNARY_OP_NEGATE:
                    if (operand_result.value == INT32_MIN) {
                        return semantic_error(SEMANTIC_ERROR_ARITHMETIC_OVERFLOW, node->location);
                    }
                    return semantic_success(-operand_result.value);
                default:
                    return semantic_error(SEMANTIC_ERROR_INVALID_AST, node->location);
            }
        }
        default:
            return semantic_error(SEMANTIC_ERROR_INVALID_AST, node->location);
    }
}

SemanticResult semantic_analyze(const AstNode* root) {
    return semantic_analyze_node(root);
}