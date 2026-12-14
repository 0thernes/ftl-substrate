#include "fsa.h"

const char *fsa_schema_json(void) {
    return
        "{\n"
        "  \"schema\": \"fsa.module.v1\",\n"
        "  \"isa\": \"FSA-1\",\n"
        "  \"word_bits\": 16,\n"
        "  \"registers\": 8,\n"
        "  \"closure\": \"every 16-bit pattern is a legal instruction\",\n"
        "  \"memory\": {\"unit\": \"byte\", \"wrap\": \"power-of-two mask\", \"null\": false, \"ub\": false},\n"
        "  \"numbers\": [\"trit9\", \"b1.58\", \"int4\", \"int8\", \"posit16.es1\", \"q16.16\", \"rns.7.8.9.11\", \"fp64.neumaier\", \"transreal\", \"dual\", \"tropical\"],\n"
        "  \"ledger_pools\": [\"E_patch\",\"E_gut\",\"E_blood\",\"E_stores\",\"E_atp\",\"E_tissue\",\"E_kinetic\",\"E_elastic\",\"E_detritus\",\"E_heat_phys\",\"E_diss_num\"],\n"
        "  \"ledger_rule\": \"FP64 Kahan-Neumaier; heat and diss are one-way; never Q16.16\",\n"
        "  \"rng\": \"Philox4x32-10 key=(seed, ver^domain^purpose) ctr=(entity,organ,tick,draw)\",\n"
        "  \"text_form\": \"fixed arity: OPC rD, rS, rT|#imm ; human labels are a secondary assembler view\",\n"
        "  \"graph_form\": \"sha256 of little-endian instruction words\",\n"
        "  \"snapshot\": \"little-endian body + sha256; UI flags excluded\"\n"
        "}\n";
}
