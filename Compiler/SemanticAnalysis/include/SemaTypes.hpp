#pragma once

#include "AST.hpp"

namespace Sema
{
    struct Scope;

    struct Block 
    {   AST::Block* block;
        std::vector<Block*> inner_blocks;
        Scope* scope;
    };
    
    struct Decl
    {
        const Scope* scope;
        const AST::LetDec* org_dec;
        AST::Type resolved_type;
        SourceManager::SourceLocation source_loc;
    };
    
    enum LookupResultType
    {
        NotFound,
        ForwardDec,
        Found,
    };
    
    struct LookUpResult
    {
        LookupResultType result;
        Decl* decl;
    };
    
    enum ScopeType
    {
        Fn, // func scope
        Blck, // regular {} scopes
        Program,
    };
}
