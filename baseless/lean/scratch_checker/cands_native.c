// Lean compiler output
// Module: cands_native
// Imports: public import Init public meta import Init
#include <lean/lean.h>
#if defined(__clang__)
#pragma clang diagnostic ignored "-Wunused-parameter"
#pragma clang diagnostic ignored "-Wunused-label"
#elif defined(__GNUC__) && !defined(__CLANG__)
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-label"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#ifdef __cplusplus
extern "C" {
#endif
lean_object* l_Lean_Name_mkStr1(lean_object*);
uint8_t l_Lean_Syntax_isOfKind(lean_object*, lean_object*);
lean_object* l_Lean_SourceInfo_fromRef(lean_object*, uint8_t);
lean_object* l_String_toRawSubstring_x27(lean_object*);
lean_object* l_Lean_addMacroScope(lean_object*, lean_object*, lean_object*);
lean_object* l_Lean_replaceRef(lean_object*, lean_object*);
lean_object* l_Lean_Syntax_node1(lean_object*, lean_object*, lean_object*);
lean_object* lean_array_to_list(lean_object*);
uint8_t lean_nat_dec_le(lean_object*, lean_object*);
lean_object* lean_nat_mul(lean_object*, lean_object*);
lean_object* lean_array_push(lean_object*, lean_object*);
lean_object* lean_get_stdout();
lean_object* lean_nat_sub(lean_object*, lean_object*);
lean_object* lean_nat_add(lean_object*, lean_object*);
lean_object* l_List_range_x27TR_go(lean_object*, lean_object*, lean_object*, lean_object*);
lean_object* l_Nat_reprFast(lean_object*);
lean_object* lean_string_append(lean_object*, lean_object*);
lean_object* lean_string_push(lean_object*, uint32_t);
lean_object* lean_obj_tag_nat(lean_object*);
lean_object* l_List_foldl___at___00Array_appendList_spec__0___redArg(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* lean_nat_div(lean_object*, lean_object*);
lean_object* lean_mk_empty_array_with_capacity(lean_object*);
lean_object* l_List_get_x21Internal___redArg(lean_object*, lean_object*, lean_object*);
lean_object* lean_string_utf8_byte_size(lean_object*);
lean_object* l_String_Slice_toNatImpl_x21(lean_object*);
lean_object* lean_io_mono_ms_now();
lean_object* lean_nat_shiftr(lean_object*, lean_object*);
uint8_t lean_nat_dec_eq(lean_object*, lean_object*);
lean_object* l_List_reverse___redArg(lean_object*);
lean_object* l_List_lengthTR___redArg(lean_object*);
lean_object* l_List_appendTR___redArg(lean_object*, lean_object*);
lean_object* l_List_reverseAux___redArg(lean_object*, lean_object*);
uint8_t l_Nat_blt(lean_object*, lean_object*);
lean_object* lean_nat_log2(lean_object*);
uint8_t lean_nat_dec_lt(lean_object*, lean_object*);
static const lean_string_object l_term_u2115___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 5, .m_data = "termℕ"};
static const lean_object* l_term_u2115___closed__0 = (const lean_object*)&l_term_u2115___closed__0_value;
static const lean_ctor_object l_term_u2115___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l_term_u2115___closed__0_value),LEAN_SCALAR_PTR_LITERAL(182, 70, 148, 59, 158, 17, 147, 87)}};
static const lean_object* l_term_u2115___closed__1 = (const lean_object*)&l_term_u2115___closed__1_value;
static const lean_string_object l_term_u2115___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 1, .m_data = "ℕ"};
static const lean_object* l_term_u2115___closed__2 = (const lean_object*)&l_term_u2115___closed__2_value;
static const lean_ctor_object l_term_u2115___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 5}, .m_objs = {((lean_object*)&l_term_u2115___closed__2_value)}};
static const lean_object* l_term_u2115___closed__3 = (const lean_object*)&l_term_u2115___closed__3_value;
static const lean_ctor_object l_term_u2115___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*3 + 0, .m_other = 3, .m_tag = 3}, .m_objs = {((lean_object*)&l_term_u2115___closed__1_value),((lean_object*)(((size_t)(1024) << 1) | 1)),((lean_object*)&l_term_u2115___closed__3_value)}};
static const lean_object* l_term_u2115___closed__4 = (const lean_object*)&l_term_u2115___closed__4_value;
LEAN_EXPORT const lean_object* l_term_u2115 = (const lean_object*)&l_term_u2115___closed__4_value;
static const lean_string_object l___aux__cands__native______macroRules__term_u2115__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = "Nat"};
static const lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__0 = (const lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__0_value;
static lean_once_cell_t l___aux__cands__native______macroRules__term_u2115__1___closed__1_once = LEAN_ONCE_CELL_INITIALIZER;
static lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__1;
static const lean_ctor_object l___aux__cands__native______macroRules__term_u2115__1___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__0_value),LEAN_SCALAR_PTR_LITERAL(155, 221, 223, 104, 58, 13, 204, 158)}};
static const lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__2 = (const lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__2_value;
static const lean_ctor_object l___aux__cands__native______macroRules__term_u2115__1___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__2_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__3 = (const lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__3_value;
static const lean_ctor_object l___aux__cands__native______macroRules__term_u2115__1___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__2_value)}};
static const lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__4 = (const lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__4_value;
static const lean_ctor_object l___aux__cands__native______macroRules__term_u2115__1___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__4_value),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__5 = (const lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__5_value;
static const lean_ctor_object l___aux__cands__native______macroRules__term_u2115__1___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__3_value),((lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__5_value)}};
static const lean_object* l___aux__cands__native______macroRules__term_u2115__1___closed__6 = (const lean_object*)&l___aux__cands__native______macroRules__term_u2115__1___closed__6_value;
LEAN_EXPORT lean_object* l___aux__cands__native______macroRules__term_u2115__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___aux__cands__native______macroRules__term_u2115__1___boxed(lean_object*, lean_object*, lean_object*);
static const lean_string_object l___aux__cands__native______unexpand__Nat__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 6, .m_capacity = 6, .m_length = 5, .m_data = "ident"};
static const lean_object* l___aux__cands__native______unexpand__Nat__1___closed__0 = (const lean_object*)&l___aux__cands__native______unexpand__Nat__1___closed__0_value;
static const lean_ctor_object l___aux__cands__native______unexpand__Nat__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 8, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)&l___aux__cands__native______unexpand__Nat__1___closed__0_value),LEAN_SCALAR_PTR_LITERAL(52, 159, 208, 51, 14, 60, 6, 71)}};
static const lean_object* l___aux__cands__native______unexpand__Nat__1___closed__1 = (const lean_object*)&l___aux__cands__native______unexpand__Nat__1___closed__1_value;
LEAN_EXPORT lean_object* l___aux__cands__native______unexpand__Nat__1(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___aux__cands__native______unexpand__Nat__1___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorIdx___impl(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorIdx___impl___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorElim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorElim(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorElim___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_leaf_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_leaf_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_node_elim___redArg(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_node_elim(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_mn(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_mn___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_mx(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_mx___boxed(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_mk_x27(lean_object*, lean_object*);
LEAN_EXPORT uint8_t l_Baseless_Tree_hit(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_hit___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_build(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_build___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_add(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_List_foldl___at___00Baseless_Tree_ofList_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_Tree_ofList(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_mergeAcc(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_List_filterMapTR_go___at___00Baseless_nextProds_spec__0(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_List_filterMapTR_go___at___00Baseless_nextProds_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
static const lean_array_object l_Baseless_nextProds___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_array_object) + sizeof(void*)*0, .m_other = 0, .m_tag = 246}, .m_size = 0, .m_capacity = 0, .m_data = {}};
static const lean_object* l_Baseless_nextProds___closed__0 = (const lean_object*)&l_Baseless_nextProds___closed__0_value;
LEAN_EXPORT lean_object* l_Baseless_nextProds(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_nextProds___boxed(lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t l_Baseless_tabHit(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_tabHit___boxed(lean_object*, lean_object*, lean_object*);
LEAN_EXPORT uint8_t l_Baseless_ok(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_ok___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Baseless_dfs_spec__0(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_dfs(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_dfs___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Baseless_dfs_spec__0___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_run(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_run___boxed(lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_digitList(lean_object*);
LEAN_EXPORT lean_object* l_Baseless_digitList___boxed(lean_object*);
static const lean_ctor_object l_Baseless_cands___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1))}};
static const lean_object* l_Baseless_cands___closed__0 = (const lean_object*)&l_Baseless_cands___closed__0_value;
static const lean_ctor_object l_Baseless_cands___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*1 + 0, .m_other = 1, .m_tag = 1}, .m_objs = {((lean_object*)&l_Baseless_cands___closed__0_value)}};
static const lean_object* l_Baseless_cands___closed__1 = (const lean_object*)&l_Baseless_cands___closed__1_value;
static const lean_ctor_object l_Baseless_cands___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*6 + 0, .m_other = 6, .m_tag = 0}, .m_objs = {((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1)),((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)&l_Baseless_cands___closed__1_value)}};
static const lean_object* l_Baseless_cands___closed__2 = (const lean_object*)&l_Baseless_cands___closed__2_value;
static const lean_ctor_object l_Baseless_cands___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = sizeof(lean_ctor_object) + sizeof(void*)*2 + 0, .m_other = 2, .m_tag = 1}, .m_objs = {((lean_object*)(((size_t)(1) << 1) | 1)),((lean_object*)(((size_t)(0) << 1) | 1))}};
static const lean_object* l_Baseless_cands___closed__3 = (const lean_object*)&l_Baseless_cands___closed__3_value;
LEAN_EXPORT lean_object* l_Baseless_cands(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_Baseless_cands___boxed(lean_object*, lean_object*);
static const lean_string_object l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = ", "};
static const lean_object* l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1___closed__0 = (const lean_object*)&l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1___closed__0_value;
LEAN_EXPORT lean_object* l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1___boxed(lean_object*, lean_object*);
static const lean_string_object l_List_toString___at___00main_spec__1___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "[]"};
static const lean_object* l_List_toString___at___00main_spec__1___closed__0 = (const lean_object*)&l_List_toString___at___00main_spec__1___closed__0_value;
static const lean_string_object l_List_toString___at___00main_spec__1___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "["};
static const lean_object* l_List_toString___at___00main_spec__1___closed__1 = (const lean_object*)&l_List_toString___at___00main_spec__1___closed__1_value;
static const lean_string_object l_List_toString___at___00main_spec__1___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = "]"};
static const lean_object* l_List_toString___at___00main_spec__1___closed__2 = (const lean_object*)&l_List_toString___at___00main_spec__1___closed__2_value;
LEAN_EXPORT lean_object* l_List_toString___at___00main_spec__1(lean_object*);
LEAN_EXPORT lean_object* l_List_toString___at___00main_spec__1___boxed(lean_object*);
LEAN_EXPORT lean_object* l_List_filterTR_loop___at___00main_spec__0(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_IO_print___at___00IO_println___at___00main_spec__2_spec__3(lean_object*);
LEAN_EXPORT lean_object* l_IO_print___at___00IO_println___at___00main_spec__2_spec__3___boxed(lean_object*, lean_object*);
LEAN_EXPORT lean_object* l_IO_println___at___00main_spec__2(lean_object*);
LEAN_EXPORT lean_object* l_IO_println___at___00main_spec__2___boxed(lean_object*, lean_object*);
static const lean_string_object l_main___closed__0_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 1, .m_capacity = 1, .m_length = 0, .m_data = ""};
static const lean_object* l_main___closed__0 = (const lean_object*)&l_main___closed__0_value;
static const lean_string_object l_main___closed__1_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "b="};
static const lean_object* l_main___closed__1 = (const lean_object*)&l_main___closed__1_value;
static const lean_string_object l_main___closed__2_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = " D="};
static const lean_object* l_main___closed__2 = (const lean_object*)&l_main___closed__2_value;
static const lean_string_object l_main___closed__3_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 8, .m_capacity = 8, .m_length = 7, .m_data = " count="};
static const lean_object* l_main___closed__3 = (const lean_object*)&l_main___closed__3_value;
static const lean_string_object l_main___closed__4_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 2, .m_capacity = 2, .m_length = 1, .m_data = " "};
static const lean_object* l_main___closed__4 = (const lean_object*)&l_main___closed__4_value;
static const lean_string_object l_main___closed__5_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 3, .m_capacity = 3, .m_length = 2, .m_data = "  "};
static const lean_object* l_main___closed__5 = (const lean_object*)&l_main___closed__5_value;
static const lean_string_object l_main___closed__6_value = {.m_header = {.m_rc = 0, .m_cs_sz = 0, .m_other = 0, .m_tag = 249}, .m_size = 4, .m_capacity = 4, .m_length = 3, .m_data = " ms"};
static const lean_object* l_main___closed__6 = (const lean_object*)&l_main___closed__6_value;
LEAN_EXPORT lean_object* _lean_main(lean_object*);
LEAN_EXPORT lean_object* l_main___boxed(lean_object*, lean_object*);
static lean_object* _init_l___aux__cands__native______macroRules__term_u2115__1___closed__1(void){
_start:
{
lean_object* v___x_13_; lean_object* v___x_14_; 
v___x_13_ = ((lean_object*)(l___aux__cands__native______macroRules__term_u2115__1___closed__0));
v___x_14_ = l_String_toRawSubstring_x27(v___x_13_);
return v___x_14_;
}
}
LEAN_EXPORT lean_object* l___aux__cands__native______macroRules__term_u2115__1(lean_object* v_x_28_, lean_object* v_a_29_, lean_object* v_a_30_){
_start:
{
lean_object* v___x_31_; uint8_t v___x_32_; 
v___x_31_ = ((lean_object*)(l_term_u2115___closed__1));
v___x_32_ = l_Lean_Syntax_isOfKind(v_x_28_, v___x_31_);
if (v___x_32_ == 0)
{
lean_object* v___x_33_; lean_object* v___x_34_; 
v___x_33_ = lean_box(1);
v___x_34_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_34_, 0, v___x_33_);
lean_ctor_set(v___x_34_, 1, v_a_30_);
return v___x_34_;
}
else
{
lean_object* v_quotContext_35_; lean_object* v_currMacroScope_36_; lean_object* v_ref_37_; uint8_t v___x_38_; lean_object* v___x_39_; lean_object* v___x_40_; lean_object* v___x_41_; lean_object* v___x_42_; lean_object* v___x_43_; lean_object* v___x_44_; lean_object* v___x_45_; 
v_quotContext_35_ = lean_ctor_get(v_a_29_, 1);
v_currMacroScope_36_ = lean_ctor_get(v_a_29_, 2);
v_ref_37_ = lean_ctor_get(v_a_29_, 5);
v___x_38_ = 0;
v___x_39_ = l_Lean_SourceInfo_fromRef(v_ref_37_, v___x_38_);
v___x_40_ = lean_obj_once(&l___aux__cands__native______macroRules__term_u2115__1___closed__1, &l___aux__cands__native______macroRules__term_u2115__1___closed__1_once, _init_l___aux__cands__native______macroRules__term_u2115__1___closed__1);
v___x_41_ = ((lean_object*)(l___aux__cands__native______macroRules__term_u2115__1___closed__2));
lean_inc(v_currMacroScope_36_);
lean_inc(v_quotContext_35_);
v___x_42_ = l_Lean_addMacroScope(v_quotContext_35_, v___x_41_, v_currMacroScope_36_);
v___x_43_ = ((lean_object*)(l___aux__cands__native______macroRules__term_u2115__1___closed__6));
v___x_44_ = lean_alloc_ctor(3, 4, 0);
lean_ctor_set(v___x_44_, 0, v___x_39_);
lean_ctor_set(v___x_44_, 1, v___x_40_);
lean_ctor_set(v___x_44_, 2, v___x_42_);
lean_ctor_set(v___x_44_, 3, v___x_43_);
v___x_45_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_45_, 0, v___x_44_);
lean_ctor_set(v___x_45_, 1, v_a_30_);
return v___x_45_;
}
}
}
LEAN_EXPORT lean_object* l___aux__cands__native______macroRules__term_u2115__1___boxed(lean_object* v_x_46_, lean_object* v_a_47_, lean_object* v_a_48_){
_start:
{
lean_object* v_res_49_; 
v_res_49_ = l___aux__cands__native______macroRules__term_u2115__1(v_x_46_, v_a_47_, v_a_48_);
lean_dec_ref(v_a_47_);
return v_res_49_;
}
}
LEAN_EXPORT lean_object* l___aux__cands__native______unexpand__Nat__1(lean_object* v_x_53_, lean_object* v_a_54_, lean_object* v_a_55_){
_start:
{
lean_object* v___x_56_; uint8_t v___x_57_; 
v___x_56_ = ((lean_object*)(l___aux__cands__native______unexpand__Nat__1___closed__1));
lean_inc(v_x_53_);
v___x_57_ = l_Lean_Syntax_isOfKind(v_x_53_, v___x_56_);
if (v___x_57_ == 0)
{
lean_object* v___x_58_; lean_object* v___x_59_; 
lean_dec(v_x_53_);
v___x_58_ = lean_box(0);
v___x_59_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_59_, 0, v___x_58_);
lean_ctor_set(v___x_59_, 1, v_a_55_);
return v___x_59_;
}
else
{
lean_object* v_ref_60_; uint8_t v___x_61_; lean_object* v___x_62_; lean_object* v___x_63_; lean_object* v___x_64_; lean_object* v___x_65_; lean_object* v___x_66_; lean_object* v___x_67_; 
v_ref_60_ = l_Lean_replaceRef(v_x_53_, v_a_54_);
lean_dec(v_x_53_);
v___x_61_ = 0;
v___x_62_ = l_Lean_SourceInfo_fromRef(v_ref_60_, v___x_61_);
lean_dec(v_ref_60_);
v___x_63_ = ((lean_object*)(l_term_u2115___closed__1));
v___x_64_ = ((lean_object*)(l_term_u2115___closed__2));
lean_inc(v___x_62_);
v___x_65_ = lean_alloc_ctor(2, 2, 0);
lean_ctor_set(v___x_65_, 0, v___x_62_);
lean_ctor_set(v___x_65_, 1, v___x_64_);
v___x_66_ = l_Lean_Syntax_node1(v___x_62_, v___x_63_, v___x_65_);
v___x_67_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_67_, 0, v___x_66_);
lean_ctor_set(v___x_67_, 1, v_a_55_);
return v___x_67_;
}
}
}
LEAN_EXPORT lean_object* l___aux__cands__native______unexpand__Nat__1___boxed(lean_object* v_x_68_, lean_object* v_a_69_, lean_object* v_a_70_){
_start:
{
lean_object* v_res_71_; 
v_res_71_ = l___aux__cands__native______unexpand__Nat__1(v_x_68_, v_a_69_, v_a_70_);
lean_dec(v_a_69_);
return v_res_71_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorIdx___impl(lean_object* v_x_72_){
_start:
{
lean_object* v___x_73_; 
v___x_73_ = lean_obj_tag_nat(v_x_72_);
return v___x_73_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorIdx___impl___boxed(lean_object* v_x_74_){
_start:
{
lean_object* v_res_75_; 
v_res_75_ = l_Baseless_Tree_ctorIdx___impl(v_x_74_);
lean_dec_ref(v_x_74_);
return v_res_75_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorElim___redArg(lean_object* v_t_76_, lean_object* v_k_77_){
_start:
{
if (lean_obj_tag(v_t_76_) == 0)
{
lean_object* v_v_78_; lean_object* v___x_79_; 
v_v_78_ = lean_ctor_get(v_t_76_, 0);
lean_inc(v_v_78_);
lean_dec_ref_known(v_t_76_, 1);
v___x_79_ = lean_apply_1(v_k_77_, v_v_78_);
return v___x_79_;
}
else
{
lean_object* v_mn_80_; lean_object* v_mx_81_; lean_object* v_l_82_; lean_object* v_r_83_; lean_object* v___x_84_; 
v_mn_80_ = lean_ctor_get(v_t_76_, 0);
lean_inc(v_mn_80_);
v_mx_81_ = lean_ctor_get(v_t_76_, 1);
lean_inc(v_mx_81_);
v_l_82_ = lean_ctor_get(v_t_76_, 2);
lean_inc_ref(v_l_82_);
v_r_83_ = lean_ctor_get(v_t_76_, 3);
lean_inc_ref(v_r_83_);
lean_dec_ref_known(v_t_76_, 4);
v___x_84_ = lean_apply_4(v_k_77_, v_mn_80_, v_mx_81_, v_l_82_, v_r_83_);
return v___x_84_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorElim(lean_object* v_motive_85_, lean_object* v_ctorIdx_86_, lean_object* v_t_87_, lean_object* v_h_88_, lean_object* v_k_89_){
_start:
{
lean_object* v___x_90_; 
v___x_90_ = l_Baseless_Tree_ctorElim___redArg(v_t_87_, v_k_89_);
return v___x_90_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_ctorElim___boxed(lean_object* v_motive_91_, lean_object* v_ctorIdx_92_, lean_object* v_t_93_, lean_object* v_h_94_, lean_object* v_k_95_){
_start:
{
lean_object* v_res_96_; 
v_res_96_ = l_Baseless_Tree_ctorElim(v_motive_91_, v_ctorIdx_92_, v_t_93_, v_h_94_, v_k_95_);
lean_dec(v_ctorIdx_92_);
return v_res_96_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_leaf_elim___redArg(lean_object* v_t_97_, lean_object* v_leaf_98_){
_start:
{
lean_object* v___x_99_; 
v___x_99_ = l_Baseless_Tree_ctorElim___redArg(v_t_97_, v_leaf_98_);
return v___x_99_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_leaf_elim(lean_object* v_motive_100_, lean_object* v_t_101_, lean_object* v_h_102_, lean_object* v_leaf_103_){
_start:
{
lean_object* v___x_104_; 
v___x_104_ = l_Baseless_Tree_ctorElim___redArg(v_t_101_, v_leaf_103_);
return v___x_104_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_node_elim___redArg(lean_object* v_t_105_, lean_object* v_node_106_){
_start:
{
lean_object* v___x_107_; 
v___x_107_ = l_Baseless_Tree_ctorElim___redArg(v_t_105_, v_node_106_);
return v___x_107_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_node_elim(lean_object* v_motive_108_, lean_object* v_t_109_, lean_object* v_h_110_, lean_object* v_node_111_){
_start:
{
lean_object* v___x_112_; 
v___x_112_ = l_Baseless_Tree_ctorElim___redArg(v_t_109_, v_node_111_);
return v___x_112_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_mn(lean_object* v_x_113_){
_start:
{
lean_object* v_v_114_; 
v_v_114_ = lean_ctor_get(v_x_113_, 0);
lean_inc(v_v_114_);
return v_v_114_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_mn___boxed(lean_object* v_x_115_){
_start:
{
lean_object* v_res_116_; 
v_res_116_ = l_Baseless_Tree_mn(v_x_115_);
lean_dec_ref(v_x_115_);
return v_res_116_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_mx(lean_object* v_x_117_){
_start:
{
if (lean_obj_tag(v_x_117_) == 0)
{
lean_object* v_v_118_; 
v_v_118_ = lean_ctor_get(v_x_117_, 0);
lean_inc(v_v_118_);
return v_v_118_;
}
else
{
lean_object* v_mx_119_; 
v_mx_119_ = lean_ctor_get(v_x_117_, 1);
lean_inc(v_mx_119_);
return v_mx_119_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_mx___boxed(lean_object* v_x_120_){
_start:
{
lean_object* v_res_121_; 
v_res_121_ = l_Baseless_Tree_mx(v_x_120_);
lean_dec_ref(v_x_120_);
return v_res_121_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_mk_x27(lean_object* v_l_122_, lean_object* v_r_123_){
_start:
{
lean_object* v___y_125_; lean_object* v___y_126_; lean_object* v___y_127_; lean_object* v___y_138_; lean_object* v___y_139_; lean_object* v___y_143_; lean_object* v___y_147_; lean_object* v___y_148_; lean_object* v___y_153_; lean_object* v_v_155_; 
v_v_155_ = lean_ctor_get(v_l_122_, 0);
lean_inc(v_v_155_);
v___y_153_ = v_v_155_;
goto v___jp_152_;
v___jp_124_:
{
uint8_t v___x_128_; 
v___x_128_ = lean_nat_dec_le(v___y_125_, v___y_127_);
lean_dec(v___y_127_);
lean_dec(v___y_125_);
if (v___x_128_ == 0)
{
if (lean_obj_tag(v_l_122_) == 0)
{
lean_object* v_v_129_; lean_object* v___x_130_; 
v_v_129_ = lean_ctor_get(v_l_122_, 0);
lean_inc(v_v_129_);
v___x_130_ = lean_alloc_ctor(1, 4, 0);
lean_ctor_set(v___x_130_, 0, v___y_126_);
lean_ctor_set(v___x_130_, 1, v_v_129_);
lean_ctor_set(v___x_130_, 2, v_l_122_);
lean_ctor_set(v___x_130_, 3, v_r_123_);
return v___x_130_;
}
else
{
lean_object* v_mx_131_; lean_object* v___x_132_; 
v_mx_131_ = lean_ctor_get(v_l_122_, 1);
lean_inc(v_mx_131_);
v___x_132_ = lean_alloc_ctor(1, 4, 0);
lean_ctor_set(v___x_132_, 0, v___y_126_);
lean_ctor_set(v___x_132_, 1, v_mx_131_);
lean_ctor_set(v___x_132_, 2, v_l_122_);
lean_ctor_set(v___x_132_, 3, v_r_123_);
return v___x_132_;
}
}
else
{
if (lean_obj_tag(v_r_123_) == 0)
{
lean_object* v_v_133_; lean_object* v___x_134_; 
v_v_133_ = lean_ctor_get(v_r_123_, 0);
lean_inc(v_v_133_);
v___x_134_ = lean_alloc_ctor(1, 4, 0);
lean_ctor_set(v___x_134_, 0, v___y_126_);
lean_ctor_set(v___x_134_, 1, v_v_133_);
lean_ctor_set(v___x_134_, 2, v_l_122_);
lean_ctor_set(v___x_134_, 3, v_r_123_);
return v___x_134_;
}
else
{
lean_object* v_mx_135_; lean_object* v___x_136_; 
v_mx_135_ = lean_ctor_get(v_r_123_, 1);
lean_inc(v_mx_135_);
v___x_136_ = lean_alloc_ctor(1, 4, 0);
lean_ctor_set(v___x_136_, 0, v___y_126_);
lean_ctor_set(v___x_136_, 1, v_mx_135_);
lean_ctor_set(v___x_136_, 2, v_l_122_);
lean_ctor_set(v___x_136_, 3, v_r_123_);
return v___x_136_;
}
}
}
v___jp_137_:
{
if (lean_obj_tag(v_r_123_) == 0)
{
lean_object* v_v_140_; 
v_v_140_ = lean_ctor_get(v_r_123_, 0);
lean_inc(v_v_140_);
v___y_125_ = v___y_139_;
v___y_126_ = v___y_138_;
v___y_127_ = v_v_140_;
goto v___jp_124_;
}
else
{
lean_object* v_mx_141_; 
v_mx_141_ = lean_ctor_get(v_r_123_, 1);
lean_inc(v_mx_141_);
v___y_125_ = v___y_139_;
v___y_126_ = v___y_138_;
v___y_127_ = v_mx_141_;
goto v___jp_124_;
}
}
v___jp_142_:
{
if (lean_obj_tag(v_l_122_) == 0)
{
lean_object* v_v_144_; 
v_v_144_ = lean_ctor_get(v_l_122_, 0);
lean_inc(v_v_144_);
v___y_138_ = v___y_143_;
v___y_139_ = v_v_144_;
goto v___jp_137_;
}
else
{
lean_object* v_mx_145_; 
v_mx_145_ = lean_ctor_get(v_l_122_, 1);
lean_inc(v_mx_145_);
v___y_138_ = v___y_143_;
v___y_139_ = v_mx_145_;
goto v___jp_137_;
}
}
v___jp_146_:
{
uint8_t v___x_149_; 
v___x_149_ = lean_nat_dec_le(v___y_147_, v___y_148_);
lean_dec(v___y_148_);
lean_dec(v___y_147_);
if (v___x_149_ == 0)
{
lean_object* v_v_150_; 
v_v_150_ = lean_ctor_get(v_r_123_, 0);
lean_inc(v_v_150_);
v___y_143_ = v_v_150_;
goto v___jp_142_;
}
else
{
lean_object* v_v_151_; 
v_v_151_ = lean_ctor_get(v_l_122_, 0);
lean_inc(v_v_151_);
v___y_143_ = v_v_151_;
goto v___jp_142_;
}
}
v___jp_152_:
{
lean_object* v_v_154_; 
v_v_154_ = lean_ctor_get(v_r_123_, 0);
lean_inc(v_v_154_);
v___y_147_ = v___y_153_;
v___y_148_ = v_v_154_;
goto v___jp_146_;
}
}
}
LEAN_EXPORT uint8_t l_Baseless_Tree_hit(lean_object* v_lo_156_, lean_object* v_hi_157_, lean_object* v_x_158_){
_start:
{
if (lean_obj_tag(v_x_158_) == 0)
{
lean_object* v_v_159_; uint8_t v___x_160_; 
v_v_159_ = lean_ctor_get(v_x_158_, 0);
v___x_160_ = lean_nat_dec_le(v_lo_156_, v_v_159_);
if (v___x_160_ == 0)
{
return v___x_160_;
}
else
{
uint8_t v___x_161_; 
v___x_161_ = lean_nat_dec_le(v_v_159_, v_hi_157_);
return v___x_161_;
}
}
else
{
lean_object* v_mn_162_; lean_object* v_mx_163_; lean_object* v_l_164_; lean_object* v_r_165_; uint8_t v___x_166_; 
v_mn_162_ = lean_ctor_get(v_x_158_, 0);
v_mx_163_ = lean_ctor_get(v_x_158_, 1);
v_l_164_ = lean_ctor_get(v_x_158_, 2);
v_r_165_ = lean_ctor_get(v_x_158_, 3);
v___x_166_ = lean_nat_dec_le(v_mn_162_, v_hi_157_);
if (v___x_166_ == 0)
{
return v___x_166_;
}
else
{
uint8_t v___x_167_; 
v___x_167_ = lean_nat_dec_le(v_lo_156_, v_mx_163_);
if (v___x_167_ == 0)
{
return v___x_167_;
}
else
{
uint8_t v___x_168_; 
v___x_168_ = l_Baseless_Tree_hit(v_lo_156_, v_hi_157_, v_l_164_);
if (v___x_168_ == 0)
{
v_x_158_ = v_r_165_;
goto _start;
}
else
{
return v___x_168_;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_hit___boxed(lean_object* v_lo_170_, lean_object* v_hi_171_, lean_object* v_x_172_){
_start:
{
uint8_t v_res_173_; lean_object* v_r_174_; 
v_res_173_ = l_Baseless_Tree_hit(v_lo_170_, v_hi_171_, v_x_172_);
lean_dec_ref(v_x_172_);
lean_dec(v_hi_171_);
lean_dec(v_lo_170_);
v_r_174_ = lean_box(v_res_173_);
return v_r_174_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_build(lean_object* v_x_175_, lean_object* v_x_176_){
_start:
{
lean_object* v_zero_177_; uint8_t v_isZero_178_; 
v_zero_177_ = lean_unsigned_to_nat(0u);
v_isZero_178_ = lean_nat_dec_eq(v_x_175_, v_zero_177_);
if (v_isZero_178_ == 1)
{
if (lean_obj_tag(v_x_176_) == 0)
{
lean_object* v___x_179_; lean_object* v___x_180_; 
v___x_179_ = lean_box(0);
v___x_180_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v___x_180_, 0, v___x_179_);
lean_ctor_set(v___x_180_, 1, v_x_176_);
return v___x_180_;
}
else
{
lean_object* v_head_181_; lean_object* v_tail_182_; lean_object* v___x_184_; uint8_t v_isShared_185_; uint8_t v_isSharedCheck_191_; 
v_head_181_ = lean_ctor_get(v_x_176_, 0);
v_tail_182_ = lean_ctor_get(v_x_176_, 1);
v_isSharedCheck_191_ = !lean_is_exclusive(v_x_176_);
if (v_isSharedCheck_191_ == 0)
{
v___x_184_ = v_x_176_;
v_isShared_185_ = v_isSharedCheck_191_;
goto v_resetjp_183_;
}
else
{
lean_inc(v_tail_182_);
lean_inc(v_head_181_);
lean_dec(v_x_176_);
v___x_184_ = lean_box(0);
v_isShared_185_ = v_isSharedCheck_191_;
goto v_resetjp_183_;
}
v_resetjp_183_:
{
lean_object* v___x_186_; lean_object* v___x_187_; lean_object* v___x_189_; 
v___x_186_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_186_, 0, v_head_181_);
v___x_187_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_187_, 0, v___x_186_);
if (v_isShared_185_ == 0)
{
lean_ctor_set_tag(v___x_184_, 0);
lean_ctor_set(v___x_184_, 0, v___x_187_);
v___x_189_ = v___x_184_;
goto v_reusejp_188_;
}
else
{
lean_object* v_reuseFailAlloc_190_; 
v_reuseFailAlloc_190_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_190_, 0, v___x_187_);
lean_ctor_set(v_reuseFailAlloc_190_, 1, v_tail_182_);
v___x_189_ = v_reuseFailAlloc_190_;
goto v_reusejp_188_;
}
v_reusejp_188_:
{
return v___x_189_;
}
}
}
}
else
{
lean_object* v_one_192_; lean_object* v_n_193_; lean_object* v___x_194_; lean_object* v_fst_195_; 
v_one_192_ = lean_unsigned_to_nat(1u);
v_n_193_ = lean_nat_sub(v_x_175_, v_one_192_);
v___x_194_ = l_Baseless_Tree_build(v_n_193_, v_x_176_);
v_fst_195_ = lean_ctor_get(v___x_194_, 0);
if (lean_obj_tag(v_fst_195_) == 0)
{
lean_dec(v_n_193_);
return v___x_194_;
}
else
{
lean_object* v_snd_196_; lean_object* v_val_197_; lean_object* v___x_198_; lean_object* v_fst_199_; 
lean_inc_ref(v_fst_195_);
v_snd_196_ = lean_ctor_get(v___x_194_, 1);
lean_inc(v_snd_196_);
lean_dec_ref(v___x_194_);
v_val_197_ = lean_ctor_get(v_fst_195_, 0);
v___x_198_ = l_Baseless_Tree_build(v_n_193_, v_snd_196_);
lean_dec(v_n_193_);
v_fst_199_ = lean_ctor_get(v___x_198_, 0);
lean_inc(v_fst_199_);
if (lean_obj_tag(v_fst_199_) == 0)
{
lean_object* v_snd_200_; lean_object* v___x_202_; uint8_t v_isShared_203_; uint8_t v_isSharedCheck_207_; 
v_snd_200_ = lean_ctor_get(v___x_198_, 1);
v_isSharedCheck_207_ = !lean_is_exclusive(v___x_198_);
if (v_isSharedCheck_207_ == 0)
{
lean_object* v_unused_208_; 
v_unused_208_ = lean_ctor_get(v___x_198_, 0);
lean_dec(v_unused_208_);
v___x_202_ = v___x_198_;
v_isShared_203_ = v_isSharedCheck_207_;
goto v_resetjp_201_;
}
else
{
lean_inc(v_snd_200_);
lean_dec(v___x_198_);
v___x_202_ = lean_box(0);
v_isShared_203_ = v_isSharedCheck_207_;
goto v_resetjp_201_;
}
v_resetjp_201_:
{
lean_object* v___x_205_; 
if (v_isShared_203_ == 0)
{
lean_ctor_set(v___x_202_, 0, v_fst_195_);
v___x_205_ = v___x_202_;
goto v_reusejp_204_;
}
else
{
lean_object* v_reuseFailAlloc_206_; 
v_reuseFailAlloc_206_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_206_, 0, v_fst_195_);
lean_ctor_set(v_reuseFailAlloc_206_, 1, v_snd_200_);
v___x_205_ = v_reuseFailAlloc_206_;
goto v_reusejp_204_;
}
v_reusejp_204_:
{
return v___x_205_;
}
}
}
else
{
lean_object* v_snd_209_; lean_object* v___x_211_; uint8_t v_isShared_212_; uint8_t v_isSharedCheck_225_; 
lean_inc(v_val_197_);
lean_dec_ref_known(v_fst_195_, 1);
v_snd_209_ = lean_ctor_get(v___x_198_, 1);
v_isSharedCheck_225_ = !lean_is_exclusive(v___x_198_);
if (v_isSharedCheck_225_ == 0)
{
lean_object* v_unused_226_; 
v_unused_226_ = lean_ctor_get(v___x_198_, 0);
lean_dec(v_unused_226_);
v___x_211_ = v___x_198_;
v_isShared_212_ = v_isSharedCheck_225_;
goto v_resetjp_210_;
}
else
{
lean_inc(v_snd_209_);
lean_dec(v___x_198_);
v___x_211_ = lean_box(0);
v_isShared_212_ = v_isSharedCheck_225_;
goto v_resetjp_210_;
}
v_resetjp_210_:
{
lean_object* v_val_213_; lean_object* v___x_215_; uint8_t v_isShared_216_; uint8_t v_isSharedCheck_224_; 
v_val_213_ = lean_ctor_get(v_fst_199_, 0);
v_isSharedCheck_224_ = !lean_is_exclusive(v_fst_199_);
if (v_isSharedCheck_224_ == 0)
{
v___x_215_ = v_fst_199_;
v_isShared_216_ = v_isSharedCheck_224_;
goto v_resetjp_214_;
}
else
{
lean_inc(v_val_213_);
lean_dec(v_fst_199_);
v___x_215_ = lean_box(0);
v_isShared_216_ = v_isSharedCheck_224_;
goto v_resetjp_214_;
}
v_resetjp_214_:
{
lean_object* v___x_217_; lean_object* v___x_219_; 
v___x_217_ = l_Baseless_Tree_mk_x27(v_val_197_, v_val_213_);
if (v_isShared_216_ == 0)
{
lean_ctor_set(v___x_215_, 0, v___x_217_);
v___x_219_ = v___x_215_;
goto v_reusejp_218_;
}
else
{
lean_object* v_reuseFailAlloc_223_; 
v_reuseFailAlloc_223_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_223_, 0, v___x_217_);
v___x_219_ = v_reuseFailAlloc_223_;
goto v_reusejp_218_;
}
v_reusejp_218_:
{
lean_object* v___x_221_; 
if (v_isShared_212_ == 0)
{
lean_ctor_set(v___x_211_, 0, v___x_219_);
v___x_221_ = v___x_211_;
goto v_reusejp_220_;
}
else
{
lean_object* v_reuseFailAlloc_222_; 
v_reuseFailAlloc_222_ = lean_alloc_ctor(0, 2, 0);
lean_ctor_set(v_reuseFailAlloc_222_, 0, v___x_219_);
lean_ctor_set(v_reuseFailAlloc_222_, 1, v_snd_209_);
v___x_221_ = v_reuseFailAlloc_222_;
goto v_reusejp_220_;
}
v_reusejp_220_:
{
return v___x_221_;
}
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_build___boxed(lean_object* v_x_227_, lean_object* v_x_228_){
_start:
{
lean_object* v_res_229_; 
v_res_229_ = l_Baseless_Tree_build(v_x_227_, v_x_228_);
lean_dec(v_x_227_);
return v_res_229_;
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_add(lean_object* v_o_230_, lean_object* v_x_231_){
_start:
{
if (lean_obj_tag(v_o_230_) == 0)
{
lean_object* v___x_232_; lean_object* v___x_233_; 
v___x_232_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_232_, 0, v_x_231_);
v___x_233_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v___x_233_, 0, v___x_232_);
return v___x_233_;
}
else
{
lean_object* v_val_234_; lean_object* v___x_236_; uint8_t v_isShared_237_; uint8_t v_isSharedCheck_243_; 
v_val_234_ = lean_ctor_get(v_o_230_, 0);
v_isSharedCheck_243_ = !lean_is_exclusive(v_o_230_);
if (v_isSharedCheck_243_ == 0)
{
v___x_236_ = v_o_230_;
v_isShared_237_ = v_isSharedCheck_243_;
goto v_resetjp_235_;
}
else
{
lean_inc(v_val_234_);
lean_dec(v_o_230_);
v___x_236_ = lean_box(0);
v_isShared_237_ = v_isSharedCheck_243_;
goto v_resetjp_235_;
}
v_resetjp_235_:
{
lean_object* v___x_238_; lean_object* v___x_239_; lean_object* v___x_241_; 
v___x_238_ = lean_alloc_ctor(0, 1, 0);
lean_ctor_set(v___x_238_, 0, v_x_231_);
v___x_239_ = l_Baseless_Tree_mk_x27(v_val_234_, v___x_238_);
if (v_isShared_237_ == 0)
{
lean_ctor_set(v___x_236_, 0, v___x_239_);
v___x_241_ = v___x_236_;
goto v_reusejp_240_;
}
else
{
lean_object* v_reuseFailAlloc_242_; 
v_reuseFailAlloc_242_ = lean_alloc_ctor(1, 1, 0);
lean_ctor_set(v_reuseFailAlloc_242_, 0, v___x_239_);
v___x_241_ = v_reuseFailAlloc_242_;
goto v_reusejp_240_;
}
v_reusejp_240_:
{
return v___x_241_;
}
}
}
}
}
LEAN_EXPORT lean_object* l_List_foldl___at___00Baseless_Tree_ofList_spec__0(lean_object* v_x_244_, lean_object* v_x_245_){
_start:
{
if (lean_obj_tag(v_x_245_) == 0)
{
return v_x_244_;
}
else
{
lean_object* v_head_246_; lean_object* v_tail_247_; lean_object* v___x_248_; 
v_head_246_ = lean_ctor_get(v_x_245_, 0);
lean_inc(v_head_246_);
v_tail_247_ = lean_ctor_get(v_x_245_, 1);
lean_inc(v_tail_247_);
lean_dec_ref_known(v_x_245_, 2);
v___x_248_ = l_Baseless_Tree_add(v_x_244_, v_head_246_);
v_x_244_ = v___x_248_;
v_x_245_ = v_tail_247_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_Tree_ofList(lean_object* v_xs_250_){
_start:
{
lean_object* v___x_251_; lean_object* v___x_252_; lean_object* v___x_253_; lean_object* v___x_254_; lean_object* v_p_255_; lean_object* v_fst_256_; lean_object* v_snd_257_; lean_object* v___x_258_; 
v___x_251_ = l_List_lengthTR___redArg(v_xs_250_);
v___x_252_ = lean_nat_log2(v___x_251_);
lean_dec(v___x_251_);
v___x_253_ = lean_unsigned_to_nat(1u);
v___x_254_ = lean_nat_add(v___x_252_, v___x_253_);
lean_dec(v___x_252_);
v_p_255_ = l_Baseless_Tree_build(v___x_254_, v_xs_250_);
lean_dec(v___x_254_);
v_fst_256_ = lean_ctor_get(v_p_255_, 0);
lean_inc(v_fst_256_);
v_snd_257_ = lean_ctor_get(v_p_255_, 1);
lean_inc(v_snd_257_);
lean_dec_ref(v_p_255_);
v___x_258_ = l_List_foldl___at___00Baseless_Tree_ofList_spec__0(v_fst_256_, v_snd_257_);
return v___x_258_;
}
}
LEAN_EXPORT lean_object* l_Baseless_mergeAcc(lean_object* v_x_259_, lean_object* v_x_260_, lean_object* v_x_261_, lean_object* v_x_262_){
_start:
{
lean_object* v_zero_263_; uint8_t v_isZero_264_; 
v_zero_263_ = lean_unsigned_to_nat(0u);
v_isZero_264_ = lean_nat_dec_eq(v_x_259_, v_zero_263_);
if (v_isZero_264_ == 1)
{
lean_object* v___x_265_; lean_object* v___x_266_; 
lean_dec(v_x_259_);
v___x_265_ = l_List_appendTR___redArg(v_x_260_, v_x_261_);
v___x_266_ = l_List_reverseAux___redArg(v_x_262_, v___x_265_);
return v___x_266_;
}
else
{
if (lean_obj_tag(v_x_260_) == 0)
{
lean_object* v___x_267_; 
lean_dec(v_x_259_);
v___x_267_ = l_List_reverseAux___redArg(v_x_262_, v_x_261_);
return v___x_267_;
}
else
{
if (lean_obj_tag(v_x_261_) == 0)
{
lean_object* v___x_268_; 
lean_dec(v_x_259_);
v___x_268_ = l_List_reverseAux___redArg(v_x_262_, v_x_260_);
return v___x_268_;
}
else
{
lean_object* v_head_269_; lean_object* v_tail_270_; lean_object* v_head_271_; lean_object* v_tail_272_; lean_object* v_one_273_; lean_object* v_n_274_; uint8_t v___x_275_; 
v_head_269_ = lean_ctor_get(v_x_260_, 0);
v_tail_270_ = lean_ctor_get(v_x_260_, 1);
v_head_271_ = lean_ctor_get(v_x_261_, 0);
v_tail_272_ = lean_ctor_get(v_x_261_, 1);
v_one_273_ = lean_unsigned_to_nat(1u);
v_n_274_ = lean_nat_sub(v_x_259_, v_one_273_);
lean_dec(v_x_259_);
v___x_275_ = l_Nat_blt(v_head_269_, v_head_271_);
if (v___x_275_ == 0)
{
lean_object* v___x_277_; uint8_t v_isShared_278_; uint8_t v_isSharedCheck_288_; 
lean_inc(v_tail_272_);
lean_inc(v_head_271_);
v_isSharedCheck_288_ = !lean_is_exclusive(v_x_261_);
if (v_isSharedCheck_288_ == 0)
{
lean_object* v_unused_289_; lean_object* v_unused_290_; 
v_unused_289_ = lean_ctor_get(v_x_261_, 1);
lean_dec(v_unused_289_);
v_unused_290_ = lean_ctor_get(v_x_261_, 0);
lean_dec(v_unused_290_);
v___x_277_ = v_x_261_;
v_isShared_278_ = v_isSharedCheck_288_;
goto v_resetjp_276_;
}
else
{
lean_dec(v_x_261_);
v___x_277_ = lean_box(0);
v_isShared_278_ = v_isSharedCheck_288_;
goto v_resetjp_276_;
}
v_resetjp_276_:
{
uint8_t v___x_279_; 
v___x_279_ = l_Nat_blt(v_head_271_, v_head_269_);
if (v___x_279_ == 0)
{
lean_object* v___x_281_; 
lean_inc(v_tail_270_);
lean_inc(v_head_269_);
lean_dec(v_head_271_);
lean_dec_ref_known(v_x_260_, 2);
if (v_isShared_278_ == 0)
{
lean_ctor_set(v___x_277_, 1, v_x_262_);
lean_ctor_set(v___x_277_, 0, v_head_269_);
v___x_281_ = v___x_277_;
goto v_reusejp_280_;
}
else
{
lean_object* v_reuseFailAlloc_283_; 
v_reuseFailAlloc_283_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_283_, 0, v_head_269_);
lean_ctor_set(v_reuseFailAlloc_283_, 1, v_x_262_);
v___x_281_ = v_reuseFailAlloc_283_;
goto v_reusejp_280_;
}
v_reusejp_280_:
{
v_x_259_ = v_n_274_;
v_x_260_ = v_tail_270_;
v_x_261_ = v_tail_272_;
v_x_262_ = v___x_281_;
goto _start;
}
}
else
{
lean_object* v___x_285_; 
if (v_isShared_278_ == 0)
{
lean_ctor_set(v___x_277_, 1, v_x_262_);
v___x_285_ = v___x_277_;
goto v_reusejp_284_;
}
else
{
lean_object* v_reuseFailAlloc_287_; 
v_reuseFailAlloc_287_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_287_, 0, v_head_271_);
lean_ctor_set(v_reuseFailAlloc_287_, 1, v_x_262_);
v___x_285_ = v_reuseFailAlloc_287_;
goto v_reusejp_284_;
}
v_reusejp_284_:
{
v_x_259_ = v_n_274_;
v_x_261_ = v_tail_272_;
v_x_262_ = v___x_285_;
goto _start;
}
}
}
}
else
{
lean_object* v___x_292_; uint8_t v_isShared_293_; uint8_t v_isSharedCheck_298_; 
lean_inc(v_tail_270_);
lean_inc(v_head_269_);
v_isSharedCheck_298_ = !lean_is_exclusive(v_x_260_);
if (v_isSharedCheck_298_ == 0)
{
lean_object* v_unused_299_; lean_object* v_unused_300_; 
v_unused_299_ = lean_ctor_get(v_x_260_, 1);
lean_dec(v_unused_299_);
v_unused_300_ = lean_ctor_get(v_x_260_, 0);
lean_dec(v_unused_300_);
v___x_292_ = v_x_260_;
v_isShared_293_ = v_isSharedCheck_298_;
goto v_resetjp_291_;
}
else
{
lean_dec(v_x_260_);
v___x_292_ = lean_box(0);
v_isShared_293_ = v_isSharedCheck_298_;
goto v_resetjp_291_;
}
v_resetjp_291_:
{
lean_object* v___x_295_; 
if (v_isShared_293_ == 0)
{
lean_ctor_set(v___x_292_, 1, v_x_262_);
v___x_295_ = v___x_292_;
goto v_reusejp_294_;
}
else
{
lean_object* v_reuseFailAlloc_297_; 
v_reuseFailAlloc_297_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_297_, 0, v_head_269_);
lean_ctor_set(v_reuseFailAlloc_297_, 1, v_x_262_);
v___x_295_ = v_reuseFailAlloc_297_;
goto v_reusejp_294_;
}
v_reusejp_294_:
{
v_x_259_ = v_n_274_;
v_x_260_ = v_tail_270_;
v_x_262_ = v___x_295_;
goto _start;
}
}
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_List_filterMapTR_go___at___00Baseless_nextProds_spec__0(lean_object* v_u_301_, lean_object* v_head_302_, lean_object* v_a_303_, lean_object* v_a_304_){
_start:
{
if (lean_obj_tag(v_a_303_) == 0)
{
lean_object* v___x_305_; 
v___x_305_ = lean_array_to_list(v_a_304_);
return v___x_305_;
}
else
{
lean_object* v_head_306_; lean_object* v_tail_307_; uint8_t v___x_308_; 
v_head_306_ = lean_ctor_get(v_a_303_, 0);
v_tail_307_ = lean_ctor_get(v_a_303_, 1);
v___x_308_ = lean_nat_dec_le(v_u_301_, v_head_306_);
if (v___x_308_ == 0)
{
v_a_303_ = v_tail_307_;
goto _start;
}
else
{
lean_object* v___x_310_; lean_object* v___x_311_; 
v___x_310_ = lean_nat_mul(v_head_302_, v_head_306_);
v___x_311_ = lean_array_push(v_a_304_, v___x_310_);
v_a_303_ = v_tail_307_;
v_a_304_ = v___x_311_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* l_List_filterMapTR_go___at___00Baseless_nextProds_spec__0___boxed(lean_object* v_u_313_, lean_object* v_head_314_, lean_object* v_a_315_, lean_object* v_a_316_){
_start:
{
lean_object* v_res_317_; 
v_res_317_ = l_List_filterMapTR_go___at___00Baseless_nextProds_spec__0(v_u_313_, v_head_314_, v_a_315_, v_a_316_);
lean_dec(v_a_315_);
lean_dec(v_head_314_);
lean_dec(v_u_313_);
return v_res_317_;
}
}
LEAN_EXPORT lean_object* l_Baseless_nextProds(lean_object* v_K_320_, lean_object* v_t_321_, lean_object* v_S_322_, lean_object* v_x_323_){
_start:
{
if (lean_obj_tag(v_x_323_) == 0)
{
return v_x_323_;
}
else
{
lean_object* v_head_324_; lean_object* v_tail_325_; lean_object* v_r_326_; lean_object* v___x_327_; lean_object* v___x_328_; lean_object* v___x_329_; lean_object* v___x_330_; lean_object* v_u_331_; lean_object* v___x_332_; lean_object* v_q_333_; lean_object* v___x_334_; lean_object* v___x_335_; lean_object* v___x_336_; lean_object* v___x_337_; lean_object* v___x_338_; 
v_head_324_ = lean_ctor_get(v_x_323_, 0);
v_tail_325_ = lean_ctor_get(v_x_323_, 1);
v_r_326_ = l_Baseless_nextProds(v_K_320_, v_t_321_, v_S_322_, v_tail_325_);
v___x_327_ = lean_nat_mul(v_head_324_, v_K_320_);
v___x_328_ = lean_unsigned_to_nat(1u);
v___x_329_ = lean_nat_sub(v___x_327_, v___x_328_);
v___x_330_ = lean_nat_add(v_t_321_, v___x_329_);
lean_dec(v___x_329_);
v_u_331_ = lean_nat_div(v___x_330_, v___x_327_);
lean_dec(v___x_327_);
lean_dec(v___x_330_);
v___x_332_ = ((lean_object*)(l_Baseless_nextProds___closed__0));
v_q_333_ = l_List_filterMapTR_go___at___00Baseless_nextProds_spec__0(v_u_331_, v_head_324_, v_S_322_, v___x_332_);
lean_dec(v_u_331_);
v___x_334_ = l_List_lengthTR___redArg(v_q_333_);
v___x_335_ = l_List_lengthTR___redArg(v_r_326_);
v___x_336_ = lean_nat_add(v___x_334_, v___x_335_);
lean_dec(v___x_335_);
lean_dec(v___x_334_);
v___x_337_ = lean_box(0);
v___x_338_ = l_Baseless_mergeAcc(v___x_336_, v_q_333_, v_r_326_, v___x_337_);
return v___x_338_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_nextProds___boxed(lean_object* v_K_339_, lean_object* v_t_340_, lean_object* v_S_341_, lean_object* v_x_342_){
_start:
{
lean_object* v_res_343_; 
v_res_343_ = l_Baseless_nextProds(v_K_339_, v_t_340_, v_S_341_, v_x_342_);
lean_dec(v_x_342_);
lean_dec(v_S_341_);
lean_dec(v_t_340_);
lean_dec(v_K_339_);
return v_res_343_;
}
}
LEAN_EXPORT uint8_t l_Baseless_tabHit(lean_object* v_lo_344_, lean_object* v_hi_345_, lean_object* v_x_346_){
_start:
{
if (lean_obj_tag(v_x_346_) == 0)
{
uint8_t v___x_347_; 
v___x_347_ = 0;
return v___x_347_;
}
else
{
lean_object* v_val_348_; uint8_t v___x_349_; 
v_val_348_ = lean_ctor_get(v_x_346_, 0);
v___x_349_ = l_Baseless_Tree_hit(v_lo_344_, v_hi_345_, v_val_348_);
return v___x_349_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_tabHit___boxed(lean_object* v_lo_350_, lean_object* v_hi_351_, lean_object* v_x_352_){
_start:
{
uint8_t v_res_353_; lean_object* v_r_354_; 
v_res_353_ = l_Baseless_tabHit(v_lo_350_, v_hi_351_, v_x_352_);
lean_dec(v_x_352_);
lean_dec(v_hi_351_);
lean_dec(v_lo_350_);
v_r_354_ = lean_box(v_res_353_);
return v_r_354_;
}
}
LEAN_EXPORT uint8_t l_Baseless_ok(lean_object* v_c_355_, lean_object* v_K_356_, lean_object* v_l_357_, lean_object* v_F_358_, lean_object* v_V_359_){
_start:
{
lean_object* v_m_360_; lean_object* v_B_361_; lean_object* v_R_362_; lean_object* v_G_363_; lean_object* v_C_364_; lean_object* v_tab_365_; lean_object* v___x_366_; uint8_t v___x_367_; 
v_m_360_ = lean_ctor_get(v_l_357_, 0);
v_B_361_ = lean_ctor_get(v_l_357_, 1);
v_R_362_ = lean_ctor_get(v_l_357_, 2);
v_G_363_ = lean_ctor_get(v_l_357_, 3);
v_C_364_ = lean_ctor_get(v_l_357_, 4);
v_tab_365_ = lean_ctor_get(v_l_357_, 5);
v___x_366_ = lean_unsigned_to_nat(0u);
v___x_367_ = lean_nat_dec_eq(v_m_360_, v___x_366_);
if (v___x_367_ == 0)
{
lean_object* v_A_368_; lean_object* v___x_369_; lean_object* v___x_370_; lean_object* v___x_371_; uint8_t v___x_372_; 
v_A_368_ = lean_nat_mul(v_V_359_, v_B_361_);
v___x_369_ = lean_nat_add(v_A_368_, v_R_362_);
v___x_370_ = lean_nat_mul(v_F_358_, v_C_364_);
v___x_371_ = lean_nat_add(v___x_370_, v_G_363_);
lean_dec(v___x_370_);
v___x_372_ = lean_nat_dec_le(v___x_369_, v___x_371_);
lean_dec(v___x_371_);
if (v___x_372_ == 0)
{
lean_dec(v___x_369_);
lean_dec(v_A_368_);
return v___x_372_;
}
else
{
lean_object* v___x_373_; lean_object* v___x_374_; lean_object* v___x_375_; lean_object* v_q_376_; lean_object* v___x_377_; lean_object* v___x_378_; lean_object* v_lo_379_; lean_object* v___x_380_; lean_object* v___x_381_; lean_object* v___x_382_; lean_object* v_hi_383_; uint8_t v___x_384_; 
v___x_373_ = lean_nat_add(v_F_358_, v_m_360_);
v___x_374_ = lean_nat_add(v___x_373_, v_c_355_);
lean_dec(v___x_373_);
v___x_375_ = lean_unsigned_to_nat(1u);
v_q_376_ = lean_nat_sub(v___x_374_, v___x_375_);
lean_dec(v___x_374_);
v___x_377_ = lean_nat_sub(v_q_376_, v___x_375_);
v___x_378_ = lean_nat_add(v___x_369_, v___x_377_);
lean_dec(v___x_377_);
lean_dec(v___x_369_);
v_lo_379_ = lean_nat_div(v___x_378_, v_q_376_);
lean_dec(v_q_376_);
lean_dec(v___x_378_);
v___x_380_ = lean_nat_add(v_A_368_, v_B_361_);
lean_dec(v_A_368_);
v___x_381_ = lean_nat_sub(v___x_380_, v___x_375_);
lean_dec(v___x_380_);
v___x_382_ = lean_nat_add(v_F_358_, v___x_375_);
v_hi_383_ = lean_nat_div(v___x_381_, v___x_382_);
lean_dec(v___x_382_);
lean_dec(v___x_381_);
v___x_384_ = lean_nat_dec_le(v_lo_379_, v_hi_383_);
if (v___x_384_ == 0)
{
lean_dec(v_hi_383_);
lean_dec(v_lo_379_);
return v___x_384_;
}
else
{
lean_object* v___x_385_; uint8_t v___x_386_; 
v___x_385_ = lean_nat_mul(v_lo_379_, v_K_356_);
v___x_386_ = lean_nat_dec_le(v_B_361_, v___x_385_);
lean_dec(v___x_385_);
if (v___x_386_ == 0)
{
lean_dec(v_hi_383_);
lean_dec(v_lo_379_);
return v___x_384_;
}
else
{
uint8_t v___x_387_; 
v___x_387_ = l_Baseless_tabHit(v_lo_379_, v_hi_383_, v_tab_365_);
lean_dec(v_hi_383_);
lean_dec(v_lo_379_);
return v___x_387_;
}
}
}
}
else
{
uint8_t v___x_388_; 
v___x_388_ = lean_nat_dec_eq(v_F_358_, v_V_359_);
return v___x_388_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_ok___boxed(lean_object* v_c_389_, lean_object* v_K_390_, lean_object* v_l_391_, lean_object* v_F_392_, lean_object* v_V_393_){
_start:
{
uint8_t v_res_394_; lean_object* v_r_395_; 
v_res_394_ = l_Baseless_ok(v_c_389_, v_K_390_, v_l_391_, v_F_392_, v_V_393_);
lean_dec(v_V_393_);
lean_dec(v_F_392_);
lean_dec_ref(v_l_391_);
lean_dec(v_K_390_);
lean_dec(v_c_389_);
v_r_395_ = lean_box(v_res_394_);
return v_r_395_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Baseless_dfs_spec__0(lean_object* v_x_396_, lean_object* v_x_397_, lean_object* v_b_398_, lean_object* v_c_399_, lean_object* v_K_400_, lean_object* v_head_401_, lean_object* v_ds_402_, lean_object* v_tail_403_, lean_object* v_a_404_, lean_object* v_a_405_){
_start:
{
if (lean_obj_tag(v_a_404_) == 0)
{
lean_object* v___x_406_; 
v___x_406_ = lean_array_to_list(v_a_405_);
return v___x_406_;
}
else
{
lean_object* v_head_407_; lean_object* v_tail_408_; lean_object* v___y_410_; lean_object* v___x_413_; lean_object* v_F_x27_414_; lean_object* v___x_415_; lean_object* v_V_x27_416_; uint8_t v___x_417_; 
v_head_407_ = lean_ctor_get(v_a_404_, 0);
v_tail_408_ = lean_ctor_get(v_a_404_, 1);
v___x_413_ = lean_nat_add(v_x_396_, v_head_407_);
v_F_x27_414_ = lean_nat_mul(v___x_413_, v_head_407_);
lean_dec(v___x_413_);
v___x_415_ = lean_nat_mul(v_x_397_, v_b_398_);
v_V_x27_416_ = lean_nat_add(v___x_415_, v_head_407_);
lean_dec(v___x_415_);
v___x_417_ = l_Baseless_ok(v_c_399_, v_K_400_, v_head_401_, v_F_x27_414_, v_V_x27_416_);
if (v___x_417_ == 0)
{
lean_object* v___x_418_; 
lean_dec(v_V_x27_416_);
lean_dec(v_F_x27_414_);
v___x_418_ = lean_box(0);
v___y_410_ = v___x_418_;
goto v___jp_409_;
}
else
{
lean_object* v___x_419_; 
v___x_419_ = l_Baseless_dfs(v_ds_402_, v_b_398_, v_c_399_, v_K_400_, v_tail_403_, v_F_x27_414_, v_V_x27_416_);
lean_dec(v_F_x27_414_);
v___y_410_ = v___x_419_;
goto v___jp_409_;
}
v___jp_409_:
{
lean_object* v___x_411_; 
v___x_411_ = l_List_foldl___at___00Array_appendList_spec__0___redArg(v_a_405_, v___y_410_);
v_a_404_ = v_tail_408_;
v_a_405_ = v___x_411_;
goto _start;
}
}
}
}
LEAN_EXPORT lean_object* l_Baseless_dfs(lean_object* v_ds_420_, lean_object* v_b_421_, lean_object* v_c_422_, lean_object* v_K_423_, lean_object* v_x_424_, lean_object* v_x_425_, lean_object* v_x_426_){
_start:
{
if (lean_obj_tag(v_x_424_) == 0)
{
uint8_t v___x_427_; 
v___x_427_ = lean_nat_dec_eq(v_x_425_, v_x_426_);
if (v___x_427_ == 0)
{
lean_object* v___x_428_; 
lean_dec(v_x_426_);
v___x_428_ = lean_box(0);
return v___x_428_;
}
else
{
lean_object* v___x_429_; lean_object* v___x_430_; 
v___x_429_ = lean_box(0);
v___x_430_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v___x_430_, 0, v_x_426_);
lean_ctor_set(v___x_430_, 1, v___x_429_);
return v___x_430_;
}
}
else
{
lean_object* v_head_431_; lean_object* v_tail_432_; lean_object* v___x_433_; lean_object* v___x_434_; 
v_head_431_ = lean_ctor_get(v_x_424_, 0);
v_tail_432_ = lean_ctor_get(v_x_424_, 1);
v___x_433_ = ((lean_object*)(l_Baseless_nextProds___closed__0));
v___x_434_ = l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Baseless_dfs_spec__0(v_x_425_, v_x_426_, v_b_421_, v_c_422_, v_K_423_, v_head_431_, v_ds_420_, v_tail_432_, v_ds_420_, v___x_433_);
lean_dec(v_x_426_);
return v___x_434_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_dfs___boxed(lean_object* v_ds_435_, lean_object* v_b_436_, lean_object* v_c_437_, lean_object* v_K_438_, lean_object* v_x_439_, lean_object* v_x_440_, lean_object* v_x_441_){
_start:
{
lean_object* v_res_442_; 
v_res_442_ = l_Baseless_dfs(v_ds_435_, v_b_436_, v_c_437_, v_K_438_, v_x_439_, v_x_440_, v_x_441_);
lean_dec(v_x_440_);
lean_dec(v_x_439_);
lean_dec(v_K_438_);
lean_dec(v_c_437_);
lean_dec(v_b_436_);
lean_dec(v_ds_435_);
return v_res_442_;
}
}
LEAN_EXPORT lean_object* l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Baseless_dfs_spec__0___boxed(lean_object* v_x_443_, lean_object* v_x_444_, lean_object* v_b_445_, lean_object* v_c_446_, lean_object* v_K_447_, lean_object* v_head_448_, lean_object* v_ds_449_, lean_object* v_tail_450_, lean_object* v_a_451_, lean_object* v_a_452_){
_start:
{
lean_object* v_res_453_; 
v_res_453_ = l___private_Init_Data_List_Impl_0__List_flatMapTR_go___at___00Baseless_dfs_spec__0(v_x_443_, v_x_444_, v_b_445_, v_c_446_, v_K_447_, v_head_448_, v_ds_449_, v_tail_450_, v_a_451_, v_a_452_);
lean_dec(v_a_451_);
lean_dec(v_tail_450_);
lean_dec(v_ds_449_);
lean_dec_ref(v_head_448_);
lean_dec(v_K_447_);
lean_dec(v_c_446_);
lean_dec(v_b_445_);
lean_dec(v_x_444_);
lean_dec(v_x_443_);
return v_res_453_;
}
}
LEAN_EXPORT lean_object* l_Baseless_run(lean_object* v_ds_454_, lean_object* v_b_455_, lean_object* v_c_456_, lean_object* v_K_457_, lean_object* v_x_458_, lean_object* v_x_459_, lean_object* v_x_460_, lean_object* v_x_461_){
_start:
{
lean_object* v_zero_462_; uint8_t v_isZero_463_; 
v_zero_462_ = lean_unsigned_to_nat(0u);
v_isZero_463_ = lean_nat_dec_eq(v_x_458_, v_zero_462_);
if (v_isZero_463_ == 1)
{
lean_object* v___x_464_; 
lean_dec(v_x_461_);
lean_dec_ref(v_x_459_);
lean_dec(v_ds_454_);
v___x_464_ = lean_box(0);
return v___x_464_;
}
else
{
lean_object* v_m_465_; lean_object* v_B_466_; lean_object* v_R_467_; lean_object* v_G_468_; lean_object* v_C_469_; lean_object* v_one_470_; lean_object* v_n_471_; lean_object* v_ls_x27_472_; lean_object* v_B_x27_473_; lean_object* v___x_474_; lean_object* v_S_x27_475_; lean_object* v___x_476_; lean_object* v___x_477_; lean_object* v___x_478_; lean_object* v___x_479_; lean_object* v___x_480_; lean_object* v___x_481_; lean_object* v_l_x27_482_; lean_object* v___x_483_; lean_object* v___x_484_; lean_object* v___x_485_; 
v_m_465_ = lean_ctor_get(v_x_459_, 0);
lean_inc(v_m_465_);
v_B_466_ = lean_ctor_get(v_x_459_, 1);
lean_inc(v_B_466_);
v_R_467_ = lean_ctor_get(v_x_459_, 2);
lean_inc(v_R_467_);
v_G_468_ = lean_ctor_get(v_x_459_, 3);
lean_inc(v_G_468_);
v_C_469_ = lean_ctor_get(v_x_459_, 4);
lean_inc(v_C_469_);
v_one_470_ = lean_unsigned_to_nat(1u);
v_n_471_ = lean_nat_sub(v_x_458_, v_one_470_);
v_ls_x27_472_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_ls_x27_472_, 0, v_x_459_);
lean_ctor_set(v_ls_x27_472_, 1, v_x_461_);
v_B_x27_473_ = lean_nat_mul(v_B_466_, v_b_455_);
lean_inc(v_ds_454_);
v___x_474_ = l_List_reverse___redArg(v_ds_454_);
v_S_x27_475_ = l_Baseless_nextProds(v_K_457_, v_B_x27_473_, v_x_460_, v___x_474_);
lean_dec(v___x_474_);
v___x_476_ = lean_nat_add(v_m_465_, v_one_470_);
lean_dec(v_m_465_);
v___x_477_ = lean_nat_add(v_B_466_, v_R_467_);
lean_dec(v_R_467_);
lean_dec(v_B_466_);
v___x_478_ = lean_nat_mul(v_C_469_, v_c_456_);
lean_dec(v_C_469_);
v___x_479_ = lean_nat_mul(v_c_456_, v___x_478_);
v___x_480_ = lean_nat_add(v___x_479_, v_G_468_);
lean_dec(v_G_468_);
lean_dec(v___x_479_);
lean_inc(v_S_x27_475_);
v___x_481_ = l_Baseless_Tree_ofList(v_S_x27_475_);
v_l_x27_482_ = lean_alloc_ctor(0, 6, 0);
lean_ctor_set(v_l_x27_482_, 0, v___x_476_);
lean_ctor_set(v_l_x27_482_, 1, v_B_x27_473_);
lean_ctor_set(v_l_x27_482_, 2, v___x_477_);
lean_ctor_set(v_l_x27_482_, 3, v___x_480_);
lean_ctor_set(v_l_x27_482_, 4, v___x_478_);
lean_ctor_set(v_l_x27_482_, 5, v___x_481_);
v___x_483_ = l_Baseless_dfs(v_ds_454_, v_b_455_, v_c_456_, v_K_457_, v_ls_x27_472_, v_zero_462_, v_zero_462_);
v___x_484_ = l_Baseless_run(v_ds_454_, v_b_455_, v_c_456_, v_K_457_, v_n_471_, v_l_x27_482_, v_S_x27_475_, v_ls_x27_472_);
lean_dec(v_S_x27_475_);
lean_dec(v_n_471_);
v___x_485_ = l_List_appendTR___redArg(v___x_483_, v___x_484_);
return v___x_485_;
}
}
}
LEAN_EXPORT lean_object* l_Baseless_run___boxed(lean_object* v_ds_486_, lean_object* v_b_487_, lean_object* v_c_488_, lean_object* v_K_489_, lean_object* v_x_490_, lean_object* v_x_491_, lean_object* v_x_492_, lean_object* v_x_493_){
_start:
{
lean_object* v_res_494_; 
v_res_494_ = l_Baseless_run(v_ds_486_, v_b_487_, v_c_488_, v_K_489_, v_x_490_, v_x_491_, v_x_492_, v_x_493_);
lean_dec(v_x_492_);
lean_dec(v_x_490_);
lean_dec(v_K_489_);
lean_dec(v_c_488_);
lean_dec(v_b_487_);
return v_res_494_;
}
}
LEAN_EXPORT lean_object* l_Baseless_digitList(lean_object* v_b_495_){
_start:
{
lean_object* v___x_496_; lean_object* v___x_497_; lean_object* v___x_498_; lean_object* v___x_499_; lean_object* v___x_500_; 
v___x_496_ = lean_unsigned_to_nat(1u);
v___x_497_ = lean_nat_sub(v_b_495_, v___x_496_);
v___x_498_ = lean_nat_add(v___x_496_, v___x_497_);
v___x_499_ = lean_box(0);
v___x_500_ = l_List_range_x27TR_go(v___x_496_, v___x_497_, v___x_498_, v___x_499_);
return v___x_500_;
}
}
LEAN_EXPORT lean_object* l_Baseless_digitList___boxed(lean_object* v_b_501_){
_start:
{
lean_object* v_res_502_; 
v_res_502_ = l_Baseless_digitList(v_b_501_);
lean_dec(v_b_501_);
return v_res_502_;
}
}
LEAN_EXPORT lean_object* l_Baseless_cands(lean_object* v_b_514_, lean_object* v_D_515_){
_start:
{
lean_object* v___x_516_; lean_object* v___x_517_; lean_object* v___x_518_; lean_object* v___x_519_; lean_object* v___x_520_; lean_object* v___x_521_; lean_object* v___x_522_; lean_object* v___x_523_; lean_object* v___x_524_; lean_object* v___x_525_; lean_object* v___x_526_; 
v___x_516_ = l_Baseless_digitList(v_b_514_);
v___x_517_ = lean_unsigned_to_nat(1u);
v___x_518_ = lean_nat_sub(v_b_514_, v___x_517_);
v___x_519_ = lean_unsigned_to_nat(3u);
v___x_520_ = lean_nat_mul(v___x_519_, v_b_514_);
v___x_521_ = lean_unsigned_to_nat(2u);
v___x_522_ = lean_nat_shiftr(v___x_520_, v___x_521_);
lean_dec(v___x_520_);
v___x_523_ = ((lean_object*)(l_Baseless_cands___closed__2));
v___x_524_ = lean_box(0);
v___x_525_ = ((lean_object*)(l_Baseless_cands___closed__3));
v___x_526_ = l_Baseless_run(v___x_516_, v_b_514_, v___x_518_, v___x_522_, v_D_515_, v___x_523_, v___x_525_, v___x_524_);
lean_dec(v___x_522_);
lean_dec(v___x_518_);
return v___x_526_;
}
}
LEAN_EXPORT lean_object* l_Baseless_cands___boxed(lean_object* v_b_527_, lean_object* v_D_528_){
_start:
{
lean_object* v_res_529_; 
v_res_529_ = l_Baseless_cands(v_b_527_, v_D_528_);
lean_dec(v_D_528_);
lean_dec(v_b_527_);
return v_res_529_;
}
}
LEAN_EXPORT lean_object* l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1(lean_object* v_x_531_, lean_object* v_x_532_){
_start:
{
if (lean_obj_tag(v_x_532_) == 0)
{
return v_x_531_;
}
else
{
lean_object* v_head_533_; lean_object* v_tail_534_; lean_object* v___x_535_; lean_object* v___x_536_; lean_object* v___x_537_; lean_object* v___x_538_; 
v_head_533_ = lean_ctor_get(v_x_532_, 0);
v_tail_534_ = lean_ctor_get(v_x_532_, 1);
v___x_535_ = ((lean_object*)(l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1___closed__0));
v___x_536_ = lean_string_append(v_x_531_, v___x_535_);
v___x_537_ = l_Nat_reprFast(v_head_533_);
v___x_538_ = lean_string_append(v___x_536_, v___x_537_);
lean_dec_ref(v___x_537_);
v_x_531_ = v___x_538_;
v_x_532_ = v_tail_534_;
goto _start;
}
}
}
LEAN_EXPORT lean_object* l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1___boxed(lean_object* v_x_540_, lean_object* v_x_541_){
_start:
{
lean_object* v_res_542_; 
v_res_542_ = l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1(v_x_540_, v_x_541_);
lean_dec(v_x_541_);
return v_res_542_;
}
}
LEAN_EXPORT lean_object* l_List_toString___at___00main_spec__1(lean_object* v_x_546_){
_start:
{
if (lean_obj_tag(v_x_546_) == 0)
{
lean_object* v___x_547_; 
v___x_547_ = ((lean_object*)(l_List_toString___at___00main_spec__1___closed__0));
return v___x_547_;
}
else
{
lean_object* v_tail_548_; 
v_tail_548_ = lean_ctor_get(v_x_546_, 1);
if (lean_obj_tag(v_tail_548_) == 0)
{
lean_object* v_head_549_; lean_object* v___x_550_; lean_object* v___x_551_; lean_object* v___x_552_; lean_object* v___x_553_; lean_object* v___x_554_; 
v_head_549_ = lean_ctor_get(v_x_546_, 0);
v___x_550_ = ((lean_object*)(l_List_toString___at___00main_spec__1___closed__1));
v___x_551_ = l_Nat_reprFast(v_head_549_);
v___x_552_ = lean_string_append(v___x_550_, v___x_551_);
lean_dec_ref(v___x_551_);
v___x_553_ = ((lean_object*)(l_List_toString___at___00main_spec__1___closed__2));
v___x_554_ = lean_string_append(v___x_552_, v___x_553_);
return v___x_554_;
}
else
{
lean_object* v_head_555_; lean_object* v___x_556_; lean_object* v___x_557_; lean_object* v___x_558_; lean_object* v___x_559_; uint32_t v___x_560_; lean_object* v___x_561_; 
v_head_555_ = lean_ctor_get(v_x_546_, 0);
v___x_556_ = ((lean_object*)(l_List_toString___at___00main_spec__1___closed__1));
v___x_557_ = l_Nat_reprFast(v_head_555_);
v___x_558_ = lean_string_append(v___x_556_, v___x_557_);
lean_dec_ref(v___x_557_);
v___x_559_ = l_List_foldl___at___00List_toString___at___00main_spec__1_spec__1(v___x_558_, v_tail_548_);
v___x_560_ = 93;
v___x_561_ = lean_string_push(v___x_559_, v___x_560_);
return v___x_561_;
}
}
}
}
LEAN_EXPORT lean_object* l_List_toString___at___00main_spec__1___boxed(lean_object* v_x_562_){
_start:
{
lean_object* v_res_563_; 
v_res_563_ = l_List_toString___at___00main_spec__1(v_x_562_);
lean_dec(v_x_562_);
return v_res_563_;
}
}
LEAN_EXPORT lean_object* l_List_filterTR_loop___at___00main_spec__0(lean_object* v_a_564_, lean_object* v_a_565_){
_start:
{
if (lean_obj_tag(v_a_564_) == 0)
{
lean_object* v___x_566_; 
v___x_566_ = l_List_reverse___redArg(v_a_565_);
return v___x_566_;
}
else
{
lean_object* v_head_567_; lean_object* v_tail_568_; lean_object* v___x_570_; uint8_t v_isShared_571_; uint8_t v_isSharedCheck_579_; 
v_head_567_ = lean_ctor_get(v_a_564_, 0);
v_tail_568_ = lean_ctor_get(v_a_564_, 1);
v_isSharedCheck_579_ = !lean_is_exclusive(v_a_564_);
if (v_isSharedCheck_579_ == 0)
{
v___x_570_ = v_a_564_;
v_isShared_571_ = v_isSharedCheck_579_;
goto v_resetjp_569_;
}
else
{
lean_inc(v_tail_568_);
lean_inc(v_head_567_);
lean_dec(v_a_564_);
v___x_570_ = lean_box(0);
v_isShared_571_ = v_isSharedCheck_579_;
goto v_resetjp_569_;
}
v_resetjp_569_:
{
lean_object* v___x_572_; uint8_t v___x_573_; 
v___x_572_ = lean_unsigned_to_nat(1u);
v___x_573_ = lean_nat_dec_lt(v___x_572_, v_head_567_);
if (v___x_573_ == 0)
{
lean_del_object(v___x_570_);
lean_dec(v_head_567_);
v_a_564_ = v_tail_568_;
goto _start;
}
else
{
lean_object* v___x_576_; 
if (v_isShared_571_ == 0)
{
lean_ctor_set(v___x_570_, 1, v_a_565_);
v___x_576_ = v___x_570_;
goto v_reusejp_575_;
}
else
{
lean_object* v_reuseFailAlloc_578_; 
v_reuseFailAlloc_578_ = lean_alloc_ctor(1, 2, 0);
lean_ctor_set(v_reuseFailAlloc_578_, 0, v_head_567_);
lean_ctor_set(v_reuseFailAlloc_578_, 1, v_a_565_);
v___x_576_ = v_reuseFailAlloc_578_;
goto v_reusejp_575_;
}
v_reusejp_575_:
{
v_a_564_ = v_tail_568_;
v_a_565_ = v___x_576_;
goto _start;
}
}
}
}
}
}
LEAN_EXPORT lean_object* l_IO_print___at___00IO_println___at___00main_spec__2_spec__3(lean_object* v_s_580_){
_start:
{
lean_object* v___x_582_; lean_object* v_putStr_583_; lean_object* v___x_584_; 
v___x_582_ = lean_get_stdout();
v_putStr_583_ = lean_ctor_get(v___x_582_, 4);
lean_inc_ref(v_putStr_583_);
lean_dec_ref(v___x_582_);
v___x_584_ = lean_apply_2(v_putStr_583_, v_s_580_, lean_box(0));
return v___x_584_;
}
}
LEAN_EXPORT lean_object* l_IO_print___at___00IO_println___at___00main_spec__2_spec__3___boxed(lean_object* v_s_585_, lean_object* v_a_586_){
_start:
{
lean_object* v_res_587_; 
v_res_587_ = l_IO_print___at___00IO_println___at___00main_spec__2_spec__3(v_s_585_);
return v_res_587_;
}
}
LEAN_EXPORT lean_object* l_IO_println___at___00main_spec__2(lean_object* v_s_588_){
_start:
{
uint32_t v___x_590_; lean_object* v___x_591_; lean_object* v___x_592_; 
v___x_590_ = 10;
v___x_591_ = lean_string_push(v_s_588_, v___x_590_);
v___x_592_ = l_IO_print___at___00IO_println___at___00main_spec__2_spec__3(v___x_591_);
return v___x_592_;
}
}
LEAN_EXPORT lean_object* l_IO_println___at___00main_spec__2___boxed(lean_object* v_s_593_, lean_object* v_a_594_){
_start:
{
lean_object* v_res_595_; 
v_res_595_ = l_IO_println___at___00main_spec__2(v_s_593_);
return v_res_595_;
}
}
LEAN_EXPORT lean_object* _lean_main(lean_object* v_a_603_){
_start:
{
lean_object* v___x_605_; lean_object* v___x_606_; lean_object* v___x_607_; lean_object* v___x_608_; lean_object* v___x_609_; lean_object* v_b_610_; lean_object* v___x_611_; lean_object* v___x_612_; lean_object* v___x_613_; lean_object* v___x_614_; lean_object* v_D_615_; lean_object* v___x_616_; lean_object* v___x_617_; lean_object* v___x_618_; lean_object* v___x_619_; lean_object* v___x_620_; lean_object* v___x_621_; lean_object* v___x_622_; lean_object* v___x_623_; lean_object* v___x_624_; lean_object* v___x_625_; lean_object* v___x_626_; lean_object* v___x_627_; lean_object* v___x_628_; lean_object* v___x_629_; lean_object* v___x_630_; lean_object* v___x_631_; lean_object* v___x_632_; lean_object* v___x_633_; lean_object* v___x_634_; lean_object* v___x_635_; lean_object* v___x_636_; 
v___x_605_ = ((lean_object*)(l_main___closed__0));
v___x_606_ = lean_unsigned_to_nat(0u);
v___x_607_ = l_List_get_x21Internal___redArg(v___x_605_, v_a_603_, v___x_606_);
v___x_608_ = lean_string_utf8_byte_size(v___x_607_);
v___x_609_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_609_, 0, v___x_607_);
lean_ctor_set(v___x_609_, 1, v___x_606_);
lean_ctor_set(v___x_609_, 2, v___x_608_);
v_b_610_ = l_String_Slice_toNatImpl_x21(v___x_609_);
v___x_611_ = lean_unsigned_to_nat(1u);
v___x_612_ = l_List_get_x21Internal___redArg(v___x_605_, v_a_603_, v___x_611_);
lean_dec(v_a_603_);
v___x_613_ = lean_string_utf8_byte_size(v___x_612_);
v___x_614_ = lean_alloc_ctor(0, 3, 0);
lean_ctor_set(v___x_614_, 0, v___x_612_);
lean_ctor_set(v___x_614_, 1, v___x_606_);
lean_ctor_set(v___x_614_, 2, v___x_613_);
v_D_615_ = l_String_Slice_toNatImpl_x21(v___x_614_);
v___x_616_ = lean_io_mono_ms_now();
v___x_617_ = l_Baseless_cands(v_b_610_, v_D_615_);
v___x_618_ = lean_box(0);
v___x_619_ = l_List_filterTR_loop___at___00main_spec__0(v___x_617_, v___x_618_);
v___x_620_ = ((lean_object*)(l_main___closed__1));
v___x_621_ = l_Nat_reprFast(v_b_610_);
lean_dec(v_b_610_);
v___x_622_ = lean_string_append(v___x_620_, v___x_621_);
lean_dec_ref(v___x_621_);
v___x_623_ = ((lean_object*)(l_main___closed__2));
v___x_624_ = lean_string_append(v___x_622_, v___x_623_);
v___x_625_ = l_Nat_reprFast(v_D_615_);
lean_dec(v_D_615_);
v___x_626_ = lean_string_append(v___x_624_, v___x_625_);
lean_dec_ref(v___x_625_);
v___x_627_ = ((lean_object*)(l_main___closed__3));
v___x_628_ = lean_string_append(v___x_626_, v___x_627_);
v___x_629_ = l_List_lengthTR___redArg(v___x_619_);
v___x_630_ = l_Nat_reprFast(v___x_629_);
lean_dec(v___x_629_);
v___x_631_ = lean_string_append(v___x_628_, v___x_630_);
lean_dec_ref(v___x_630_);
v___x_632_ = ((lean_object*)(l_main___closed__4));
v___x_633_ = lean_string_append(v___x_631_, v___x_632_);
v___x_634_ = l_List_toString___at___00main_spec__1(v___x_619_);
lean_dec(v___x_619_);
v___x_635_ = lean_string_append(v___x_633_, v___x_634_);
lean_dec_ref(v___x_634_);
v___x_636_ = l_IO_println___at___00main_spec__2(v___x_635_);
if (lean_obj_tag(v___x_636_) == 0)
{
lean_object* v___x_637_; lean_object* v___x_638_; lean_object* v___x_639_; lean_object* v___x_640_; lean_object* v___x_641_; lean_object* v___x_642_; lean_object* v___x_643_; lean_object* v___x_644_; 
lean_dec_ref_known(v___x_636_, 1);
v___x_637_ = lean_io_mono_ms_now();
v___x_638_ = ((lean_object*)(l_main___closed__5));
v___x_639_ = lean_nat_sub(v___x_637_, v___x_616_);
lean_dec(v___x_616_);
lean_dec(v___x_637_);
v___x_640_ = l_Nat_reprFast(v___x_639_);
lean_dec(v___x_639_);
v___x_641_ = lean_string_append(v___x_638_, v___x_640_);
lean_dec_ref(v___x_640_);
v___x_642_ = ((lean_object*)(l_main___closed__6));
v___x_643_ = lean_string_append(v___x_641_, v___x_642_);
v___x_644_ = l_IO_println___at___00main_spec__2(v___x_643_);
return v___x_644_;
}
else
{
lean_dec(v___x_616_);
return v___x_636_;
}
}
}
LEAN_EXPORT lean_object* l_main___boxed(lean_object* v_a_645_, lean_object* v_a_646_){
_start:
{
lean_object* v_res_647_; 
v_res_647_ = _lean_main(v_a_645_);
return v_res_647_;
}
}
lean_object* initialize_Init(uint8_t builtin);
lean_object* initialize_Init(uint8_t builtin);
void lean_initialize_runtime_module();
static bool _G_initialized = false;
LEAN_EXPORT lean_object* initialize_cands__native(uint8_t builtin) {
lean_object * res;
if (_G_initialized) return lean_io_result_mk_ok(lean_box(0));
_G_initialized = true;
lean_initialize_runtime_module();
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
res = initialize_Init(builtin);
if (lean_io_result_is_error(res)) return res;
lean_dec_ref(res);
return lean_io_result_mk_ok(lean_box(0));
}
char ** lean_setup_args(int argc, char ** argv);
#if defined(WIN32) || defined(_WIN32)
#include <windows.h>
#endif
lean_object* run_main(int argc, char ** argv) {
    lean_object* in = lean_box(0);
    int i = argc;
    while (i > 1) {
      lean_object* n;
      i--;
      n = lean_alloc_ctor(1,2,0); lean_ctor_set(n, 0, lean_mk_string(argv[i])); lean_ctor_set(n, 1, in);
      in = n;
    }
    return _lean_main(in);
}
int main(int argc, char ** argv) {
#if defined(WIN32) || defined(_WIN32)
  SetErrorMode(SEM_FAILCRITICALERRORS);
  SetConsoleOutputCP(CP_UTF8);
#endif
  lean_object* res;
  argv = lean_setup_args(argc, argv);
  res = initialize_cands__native(1 /* builtin */);
  lean_io_mark_end_initialization();
  if (lean_io_result_is_ok(res)) {
    lean_dec_ref(res);
    lean_init_task_manager();
    res = lean_run_main(&run_main, argc, argv);
  }
  lean_finalize_task_manager();
  if (lean_io_result_is_ok(res)) {
    int ret = 0;
    lean_dec_ref(res);
    lean_finalize_for_exit_with_code(ret);
    return ret;
  } else {
    lean_io_result_show_error(res);
    lean_dec_ref(res);
    lean_finalize_for_exit_with_code(1);
    return 1;
  }
}
#ifdef __cplusplus
}
#endif
