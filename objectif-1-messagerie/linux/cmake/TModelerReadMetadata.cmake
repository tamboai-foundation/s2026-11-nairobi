# La bibliothèque épinglée utilise les métadonnées de colonnes pour relire les modèles.
# Ces déclarations alignent les en-têtes distribués avec son interface binaire.
set(headers "${CMAKE_CURRENT_BINARY_DIR}/cpp/include/ms")

function(update_header filename original replacement)
    set(path "${headers}/${filename}")
    file(READ "${path}" contents)
    string(FIND "${contents}" "${replacement}" already_updated)
    if(already_updated EQUAL -1)
        string(FIND "${contents}" "${original}" marker)
        if(marker EQUAL -1)
            message(FATAL_ERROR "En-tête TModeler inattendu dans ${path}")
        endif()
        string(REPLACE "${original}" "${replacement}" contents "${contents}")
        file(WRITE "${path}" "${contents}")
    endif()
endfunction()

update_header(TFilterBuilder.h
    "#include \"core/Tob.hpp\""
    "#include \"core/Tob.hpp\"\n#include \"db/Ttable.h\"")
update_header(TFilterBuilder.h
    "    std::vector<std::vector<std::string>> fieldsKeys;"
    "    std::vector<std::vector<std::string>> fieldsKeys;\n    std::vector<std::vector<TtableField>> tableFields;")
update_header(TmsAdapter.hpp
    "#include \"core/Tob.hpp\""
    "#include \"core/Tob.hpp\"\n#include \"db/Ttable.h\"")
update_header(TmsAdapter.hpp
    "    static bool setup(Tclass* modelClass);"
    "    static bool setup(Tclass* modelClass);\n    static std::vector<TtableField> tableFields(Tclass* modelClass);")
update_header(TitemLoad.hpp
    "#include \"ms/TmsDeep.hpp\""
    "#include \"ms/TmsDeep.hpp\"\n#include \"ms/TmsAdapter.hpp\"")
update_header(TitemLoad.hpp
    "    builder->fieldsKeys = tms->allFieldsKeys();"
    "    builder->fieldsKeys = tms->allFieldsKeys();\n    builder->tableFields = { TmsAdapter::tableFields(&Tob::instance<Ts>().clazz())... };")
