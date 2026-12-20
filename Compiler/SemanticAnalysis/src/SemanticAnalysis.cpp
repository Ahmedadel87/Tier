#include "SemanticAnalysis.hpp"
#include "PrimitiveTypes.hpp"

namespace Sema
{
    Block* ScopeBuilder::populate_block(AST::Block* block, Scope* previous_scope)
    {
        Block* populated_block = arena.make<Block>
        (
            block, 
            std::vector<Block*>{},
            arena.make<Scope>(ScopeType::Blck, block, previous_scope, source_manager)
        );

        for(const auto& stmt : block->nodes)
        {
            if(auto inner_block = std::get_if<AST::Block*>(&stmt))
            {
                populated_block->inner_blocks.push_back(populate_block(*inner_block, populated_block->scope));
            }
        }

        return populated_block;
    }

    Block* ScopeBuilder::build_scoped_program()
    {
        for(const auto& stmt : program->nodes)
        {
            if(auto* block = std::get_if<AST::Block*>(&stmt))
            {
                populated_program->inner_blocks.push_back(populate_block((*block), program_scope));
            }
        }

        return populated_program;
    }

    void SemanticAnalysis::name_resolution(AST::IdentifierExpr* identifier_expr, Scope* scope, SourceManager::SourceLocation begin_loc){
        const auto& identifier_tok = identifier_expr->identifier;

        const auto& identifier = source_manager.get_string(identifier_tok.location);

        LookUpResult result = lookup_table.lookup_symbol
        (
            std::string(identifier),
            scope, 
            begin_loc.offset
        );
        
        if(result.result != LookupResultType::Found)
        {
            diagnose
            (
                NameResolutionDiag(result, begin_loc, identifier_tok.location), 
                source_manager, 
                diag_engine
            );
        }
    }

    void SemanticAnalysis::type_resolution(AST::LetDec* let_dec, Scope* scope){
        TypeGroup expected_type = TypeGroup::Invalid;

        if(let_dec->type) 
            expected_type = getTypeGroup(let_dec->type->type);
        
        expr_analysis(let_dec->expr, expected_type, let_dec->source_loc, scope);

        if(let_dec->identifier) 
        {
            const auto& lookup_table = scope->get_lookup_table();
            const auto& var_name = std::string(source_manager.get_string(let_dec->identifier->location));

            //! we give it 0,0 source_loc indicating that no source loc exists
            AST::Type resolved_type = AST::Type(TypeGroupDefault(expected_type), {0, 0});

            lookup_table
                .at(var_name)->resolved_type = resolved_type;
        }
    }

    //* type_resolution expr_analysis
    void SemanticAnalysis::expr_analysis
        (AST::Expr* expr, TypeGroup& expected_type, SourceManager::SourceLocation dec_begin, Scope* scope)
    {
        if(expr->is(AST::Expr::Kind::BinaryExpr)){
            auto* binary_expr = static_cast<AST::BinaryExpr*>(expr);

            expr_analysis(binary_expr->lhs, expected_type, dec_begin, scope);
            expr_analysis(binary_expr->rhs, expected_type, dec_begin, scope);

            return;
        }

        if(expr->is(AST::Expr::Kind::UnaryExpr)){
            auto* unary_expr = static_cast<AST::UnaryExpr*>(expr);

            expr_analysis(unary_expr->expr, expected_type, dec_begin, scope);

            return;
        }
        
        if(expr->is(AST::Expr::Kind::IntegerLiteralExpr)){
            if(expected_type == TypeGroup::Invalid)
            {
                expected_type = TypeGroup::Integer;
                return;
            }

            auto match = matchGroups(expected_type, TypeGroup::Integer);

            if(match == TypeGroup::Invalid)
                diagnose
                (
                    TypeResolutionDiag(expr, expected_type, TypeGroup::Integer, dec_begin),
                    source_manager,
                    diag_engine
                );

            else 
                expected_type = match;
        }  

        if(expr->is(AST::Expr::Kind::StringExpr)){
            if(expected_type == TypeGroup::Invalid)
            {
                expected_type = TypeGroup::String;
                return;
            }

            auto match = matchGroups(expected_type, TypeGroup::String);

            if(match == TypeGroup::Invalid)
                diagnose
                (
                    TypeResolutionDiag(expr, expected_type, TypeGroup::String, dec_begin),
                    source_manager,
                    diag_engine
                );

            else 
                expected_type = match;
        }  

        if(expr->is(AST::Expr::Kind::IdentifierExpr)){
            auto identifier = source_manager.get_string(
                    static_cast<AST::IdentifierExpr*>(expr)->identifier.location
                );

            auto lookup = lookup_table.lookup_symbol(std::string(identifier), scope, dec_begin.offset);

            if(lookup.result != LookupResultType::Found)
                return;

            auto var_type = getTypeGroup(lookup.decl->resolved_type.type);

            if(expected_type == TypeGroup::Invalid)
            {
                expected_type = var_type;
                return;
            }

            auto match = matchGroups(expected_type, var_type);

            if(match == TypeGroup::Invalid)
                diagnose
                (
                    TypeResolutionDiag(expr, expected_type, var_type, dec_begin),
                    source_manager,
                    diag_engine
                );

            else 
                expected_type = match;
        }  
    }

    //* name_resolution expr_analysis
    void SemanticAnalysis::expr_analysis(AST::Expr* expr, Scope* scope, SourceManager::SourceLocation begin_loc){
        if(expr->is(AST::Expr::Kind::BinaryExpr)){
            auto* binary_expr = static_cast<AST::BinaryExpr*>(expr);

            expr_analysis(binary_expr->lhs, scope, begin_loc);
            expr_analysis(binary_expr->rhs, scope, begin_loc);

            return;
        }

        if(expr->is(AST::Expr::Kind::UnaryExpr)){
            auto* unary_expr = static_cast<AST::UnaryExpr*>(expr);

            expr_analysis(unary_expr->expr, scope, begin_loc);

            return;
        }
        
        if(expr->is(AST::Expr::Kind::IdentifierExpr)){
            name_resolution(static_cast<AST::IdentifierExpr*>(expr), scope, begin_loc);
        }
    }

    void SemanticAnalysis::let_dec_analysis(AST::LetDec* let_dec, Scope* scope){
        expr_analysis(let_dec->expr, scope, let_dec->source_loc);
        type_resolution(let_dec, scope);
    }

    void SemanticAnalysis::block_analysis(Block* scoped_block){
        uint16_t current_inner_block_index = 0;

        for(const auto& stmt : scoped_block->block->nodes) 
        {
            if(auto let_dec = std::get_if<AST::LetDec*>(&stmt))
            {   
                let_dec_analysis(*let_dec, scoped_block->scope);
            }

            if(auto block = std::get_if<AST::Block*>(&stmt)){
                block_analysis(scoped_block->inner_blocks.at(current_inner_block_index++));
            }
        }
    }
}