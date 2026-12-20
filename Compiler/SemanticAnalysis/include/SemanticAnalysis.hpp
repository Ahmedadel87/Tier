#pragma once

#include "SymbolTable.hpp"
#include "MemoryManager.hpp"
#include "Diagnostics.hpp"
#include "SemaDiag.hpp"
#include "SemaTypes.hpp"

namespace Sema
{
    class ScopeBuilder
    {
        private:
            Mem::Arena<1024> arena;

            LookUpTable lookup_table;

            AST::Program* program;
            
            Block* populated_program;

            Scope* program_scope;

            SourceManager::SourceManager& source_manager;

//------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------

            Block* populate_block(AST::Block* block, Scope* previous_scope);

        public:
            ScopeBuilder(AST::Program* program, SourceManager::SourceManager& source_manager) 
                : program(program), lookup_table(source_manager), source_manager(source_manager)
            {
                program_scope = arena.make<Scope>(ScopeType::Program, program, nullptr, source_manager);

                populated_program = arena.make<Block>
                (    
                    program,
                    std::vector<Block*>{},
                    program_scope
                );
            }
            
            Block* build_scoped_program();
    };

    class SemanticAnalysis
    {
        private:
            AST::Program* program;
            Block* scoped_program;

            SourceManager::SourceManager& source_manager;

            ScopeBuilder scope_builder; //! MUST BE HERE, DUE TO IT OWNING THE SCOPED PROGRAM
            LookUpTable lookup_table;

            Diag::DiagnosticEngine& diag_engine;

            void name_resolution(AST::IdentifierExpr* identifier_expr, Scope* scope, SourceManager::SourceLocation begin_loc);

            void type_resolution(AST::LetDec* let_dec, Scope* scope);

            //* for type resolution
            void expr_analysis(AST::Expr* expr, TypeGroup& expected_type, SourceManager::SourceLocation dec_begin, Scope* scope);

            //* for name resolution
            void expr_analysis(AST::Expr* expr, Scope* scope, SourceManager::SourceLocation begin_loc);

            void let_dec_analysis(AST::LetDec* let_dec, Scope* scope);

            void block_analysis(Block* scoped_block);
            
        public:
            SemanticAnalysis(SourceManager::SourceManager& source_manager, AST::Program* program, Diag::DiagnosticEngine& diag_engine)
                : source_manager(source_manager), 
                program(program), 
                scope_builder(program, source_manager), 
                diag_engine(diag_engine), 
                lookup_table(source_manager)
            {}

            void run(){
                scoped_program = scope_builder.build_scoped_program();

                block_analysis(scoped_program);
            }
    };
};