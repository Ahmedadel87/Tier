#include "SemaDiag.hpp"

namespace Sema {
    void diagnose
    (
        NameResolutionDiag diag, 
        SourceManager::SourceManager& source_manager, 
        Diag::DiagnosticEngine& diag_engine
    )
    {
        const std::string& identifier = std::string(source_manager.get_string(diag.identifierLoc));

        diag_engine.report(
            Diag::DiagnosticBuilder{}
            .begin_location(diag.beginLoc)
            .primary_location(diag.identifierLoc)
            .id(Diag::DiagnosticID::UnkownVariable)
            .severity(Diag::Severity::Error)
            .message(Diag::Message{}
                .template_id(Diag::DiagnosticID::UnkownVariable)
                .add_argument(identifier)
            )
            .add_higlight(Diag::Highlight{}
                .primary()
                .location(diag.identifierLoc)
                .message
                (
                    Diag::Message{}
                        .template_id(Diag::DiagnosticID::UnkownVariable)
                        .add_argument(std::string(identifier))
                )
            )
            .build()
        );

        if(diag.result.result == LookupResultType::ForwardDec){
            diag_engine.report(
                Diag::DiagnosticBuilder{}
                .begin_location(diag.result.decl->source_loc)
                .primary_location(diag.result.decl->org_dec->identifier->location)
                .id(Diag::DiagnosticID::FutureDecOnLine)
                .severity(Diag::Severity::Note)
                .message(Diag::Message{}
                    .template_id(Diag::DiagnosticID::FutureDecOnLine)
                    .add_argument(std::string(identifier))
                    .add_argument(source_manager.get_line_column(diag.result.decl->source_loc).first + 1) //? We add +1 because internally it is 0-based ;)
                )
                .add_higlight(Diag::Highlight{}
                    .help()
                    .location(Diag::pointer(diag.result.decl->org_dec->identifier->location))
                    .message(Diag::Message{}
                        .template_id(Diag::DiagnosticID::ConsiderMovingXBeforeX)
                        .add_argument("this declaration")
                        .add_argument("previous declaration")
                    )
                    //! Check later if a no identifier let dec can reach here
                )
                .build()
            );
        }
    }

    void diagnose
    (
        TypeResolutionDiag diag, 
        SourceManager::SourceManager& source_manager, 
        Diag::DiagnosticEngine& diag_engine
    ){
        diag_engine.report(
            Diag::DiagnosticBuilder{}
                .begin_location(diag.beginLoc)
                .primary_location(diag.expr->source_loc)
                .id(Diag::DiagnosticID::TypeMismatch)
                .severity(Diag::Severity::Error)
                .message(Diag::Message{}
                    .template_id(Diag::DiagnosticID::TypeMismatch)
                )
                .add_higlight(Diag::Highlight{}
                    .primary()
                    .location(diag.expr->source_loc)
                    .message(Diag::Message{}
                        .template_id(Diag::DiagnosticID::TypeMismatchBetweenX)
                        .add_argument(TypeGroupStringify(diag.expected_type))
                        .add_argument(TypeGroupStringify(diag.mismatch_type))
                    )
                )
                .build()
        );
    }
}