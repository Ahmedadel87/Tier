#include "SourceManager.hpp"
#include "Diagnostics.hpp"
#include "SemaTypes.hpp"
#include "PrimitiveTypes.hpp"

namespace Sema
{
    struct SemaDiag {
        SourceManager::SourceLocation beginLoc;
    
        enum class Kind {
            NameResolution,
            TypeResolution
        };
    
        Kind kind;
    
        bool is(Kind p_kind){
            return kind == p_kind;
        }
    
        explicit SemaDiag(Kind kind, SourceManager::SourceLocation source_loc)
            : kind(kind), beginLoc(source_loc)
        {}
    };
    
    struct NameResolutionDiag : public SemaDiag {
        LookUpResult result;

        SourceManager::SourceLocation identifierLoc;
    
        NameResolutionDiag
        (
            LookUpResult result,
            SourceManager::SourceLocation begin_loc, 
            SourceManager::SourceLocation identifier_loc
        )
            : 
            SemaDiag(Kind::NameResolution, begin_loc), 
            result(result), 
            identifierLoc(identifier_loc)
        {}
    };

    struct TypeResolutionDiag : public SemaDiag {
        AST::Expr* expr;

        TypeGroup expected_type;
        TypeGroup mismatch_type;
        
        TypeResolutionDiag
        (
            AST::Expr* expr,
            TypeGroup expected_type,
            TypeGroup mismatch_type,
            SourceManager::SourceLocation begin_loc
        )
            : 
            SemaDiag(Kind::TypeResolution, begin_loc), 
            expr(expr), 
            expected_type(expected_type),
            mismatch_type(mismatch_type)
        {}
    };

    void diagnose
    (
        NameResolutionDiag diag, 
        SourceManager::SourceManager& source_manager, 
        Diag::DiagnosticEngine& diag_engine
    );

    void diagnose
    (
        TypeResolutionDiag diag, 
        SourceManager::SourceManager& source_manager, 
        Diag::DiagnosticEngine& diag_engine
    );
}