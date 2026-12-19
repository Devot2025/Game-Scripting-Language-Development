#include "sce_lexer.h"
#include "sce_parser.h"
#include "sce_ast_debug.h"
#include "sce_ir.h"
#include "sce_ir_debug.h"
#include "sce_run.h"
#include "scb_file_process.h"
#include "sce_speed_alloc_leak.h"
#include "sce_code.h"
#include "sce_core.h"
uint8_t* insert_std_code(uint8_t* buf);
static int sce_view_help_process(const char * const exe_path_, size_t resolve_exe_path_idx_){
	union help_resolve_path_t{
		char thelp_path_[256];
		char buf_[256];
		char * help_path_;
	}help_paths;
	const char help_file_[] = "sce.help";
	if(resolve_exe_path_idx_ > SIZE_MAX - sizeof(help_file_)) {
		fprintf(stderr, "Help path is too long.\n");
		return -1;
	}
	size_t test_path_size_ = resolve_exe_path_idx_ + sizeof(help_file_);
	FILE * fp_ = NULL;
	if(test_path_size_ <= sizeof(help_paths.thelp_path_)){
		smart_memcpy_p(help_paths.thelp_path_, exe_path_, char, resolve_exe_path_idx_);
		smart_memcpy_p(help_paths.thelp_path_ + resolve_exe_path_idx_, help_file_, char, sizeof(help_file_));
		fp_ = fopen(help_paths.thelp_path_, "r");
		if(!fp_) goto FILE_OPEN_FAILED_LABEL;
		while((fgets(help_paths.buf_, sizeof(help_paths.buf_), fp_) != NULL)) printf("%s",help_paths.buf_);
		fclose(fp_);
		putc('\n', stdout);
	}
	else{
		help_paths.help_path_ = s_malloc(char, resolve_exe_path_idx_ + sizeof(help_file_)/*NULL*/);
		if(!help_paths.help_path_){
			fprintf(stderr, "Failed to Memory Allocation.\n");
			return -1;
		}
		smart_memcpy_p(help_paths.help_path_, exe_path_, char, resolve_exe_path_idx_);
		smart_memcpy_p(help_paths.help_path_ + resolve_exe_path_idx_, help_file_, char, sizeof(help_file_));
		fp_ = fopen(help_paths.help_path_, "r");
		if(!fp_) {
			s_free(help_paths.help_path_);
			goto FILE_OPEN_FAILED_LABEL;
		}
		char * t_path_ = help_paths.help_path_;
		while((fgets(help_paths.buf_, sizeof(help_paths.buf_), fp_) != NULL)) printf("%s",help_paths.buf_);
		fclose(fp_);
		putc('\n', stdout);
		s_free(t_path_);
	}
	return 0;
	FILE_OPEN_FAILED_LABEL:
	fprintf(stderr, "Failed to open sce.help\n");
	return -1;
}

static int resolve_sce_compiler_option(const int argc, char * const * argv, const char ** script_path, const char ** event_name, const char ** binary_path, uint64_t * const compiler_optional){
	*compiler_optional = 0;
	if(argc == 0) abort();
	const char * const exe_ = argv[0];
	size_t exe_path_ = sce_load_resolve_file_path(exe_);
	static const char help_[] = "--help";
	static const char binary_[] = "--b";
	static const char debug_[] = "--d";
	static const char object_[] = "--obj";
	static const char sce_executable_object_[] = "seo";
	static const char sce_internal_load_object[] = "ilo";
	static const char sce_external_load_object[] = "elo";
	static const char sce_protected_internal_load_object[] = "pilo";
	const uint8_t sce_db = (0x1);
	//static uint8_t sce_unko = (0);
	const uint16_t sce_seo = (0x1) << 8;
	const uint16_t sce_ilo = (0x2) << 8;
	const uint16_t sce_elo = (0x3) << 8;
	const uint16_t sce_pilo = (0x4) << 8;
	*script_path = "test.sce";
	*event_name = "EVENT1";
	*binary_path = "test.scb";
	for(int i = 1; i < argc; ++i){
		if(simple_strcmp(argv[i], debug_)){
			*compiler_optional |= sce_db;
		}
		else if(simple_strcmp(argv[i], object_)){
			++i;
			if(i < argc) {
				if(simple_strcmp(argv[i], sce_executable_object_)){
					/**111111100001111*/
					*compiler_optional &= ((uint64_t)~((uint64_t)0xFF << 8));
					*compiler_optional |= sce_seo;
				}
				else if(simple_strcmp(argv[i], sce_internal_load_object)){
					*compiler_optional &= ((uint64_t)~((uint64_t)0xFF << 8));
					*compiler_optional |= sce_ilo;
				}
				else if(simple_strcmp(argv[i], sce_external_load_object)){
					*compiler_optional &= ((uint64_t)~((uint64_t)0xFF << 8));
					*compiler_optional |= sce_elo;
				
				}
				else if(simple_strcmp(argv[i], sce_protected_internal_load_object)){
					*compiler_optional &= ((uint64_t)~((uint64_t)0xFF << 8));

					*compiler_optional |= sce_pilo;

				}
				else{
					*compiler_optional &= ((uint64_t)~((uint64_t)0xFF << 8));/*not error*/
				}
			}
			else{
				fprintf(stderr, "error: missing argument for '%s'\n", object_);
				return -1;
			}
		}
		else if(simple_strcmp(argv[i], help_)){
			//TODO:
			return sce_view_help_process(argv[0], exe_path_);
		}
		else if(simple_strcmp(argv[i], binary_)){
			++i;
			if(i < argc) 
			*binary_path = *(argv + i);
			else {
				fprintf(stderr, "error: missing argument for '%s'\n", binary_);
				return -1;
			}
		}
		else{
			*script_path = *(argv + i);
			++i;
			if(i < argc) *event_name = *(argv + i);
			else {
				fprintf(stderr, "error: missing argument for 'event name'\n");
				return -1;
			}
		}
	}
	return 1;
}

int main(int argc, char** argv) {
	printf("<----SCE LANGUAGE---->\n");
	const char* script_path;
	const char* event_name;
	const char *binary_path;
	uint64_t sce_optional_;
	int u = resolve_sce_compiler_option(argc, argv, &script_path, &event_name, &binary_path, &sce_optional_);
	if(!u) return EXIT_SUCCESS;
	else if(u < 0)return EXIT_FAILURE;
	uint8_t* source_buf = load_files((const uint8_t*)script_path);
	if (!source_buf) {
		fprintf(stderr, "Failed to read script: %s\n", script_path);
		return EXIT_FAILURE;
	}
	uint8_t* buf = insert_std_code(source_buf);
	if (!buf) {
		s_free(source_buf);
		fprintf(stderr, "Failed to add standard declarations.\n");
		return EXIT_FAILURE;
	}

	Sce_Lexer_Token_Lists lex_ = start_lexer_sce(buf);

	Sce_Ast_Node * ast_ = start_build_sce_ast(&lex_);
	s_free(buf);
	delete_lexer_sce_lists(&lex_);
	if (!ast_) {
		fprintf(stderr, "Failed to parse script: %s\n", script_path);
		return EXIT_FAILURE;
	}
	size_t resolve_path = sce_load_resolve_file_path(script_path);
	bool ir_is_error = false;
	Sce_Binary_Section ir = sce_start_build_binary_run_code(&ir_is_error, ast_, script_path, resolve_path);
	///start_print_ast_debug(sce_ast);
	delete_sce_ast_node(ast_);
	
	if (ir_is_error || !ir.instructions || !ir.count) {
		delete_sce_binary_instructions(&ir);
		fprintf(stderr, "Failed to compile script: %s\n", script_path);
		putchar('\n');
		putchar('\n');
		putchar('\n');
		return EXIT_FAILURE;
	}
	print_sce_ir(ir, false);
	printf("RUN >> "); getchar();
	sce_rflush(stdin);
	putchar('\n');
	Sce_VM_Context ctx_;
	start_sce_vm_context(&ctx_, ir);
	do{
		run_sce_vm_context(&ctx_.ctx_, (const uint8_t*)event_name);
		int i;
		printf("\n\nend(True : False, 1 : 0) => ");
		scanf("%d", &i);
		if(i) break;
		sce_rflush(stdin);
	}while(1);
	bool runtime_error = ctx_.ctx_.ctx_status.vm_error_status.unwind_ != SCE_OS_EXCEPTION;
	create_bc_file(&ir, binary_path);
	delete_sce_binary_instructions(&ir);
	run_vm_context_symbol(&ctx_.ctx_);
	delete_run_vm_ctx(&ctx_.ctx_);
	dump_sce_speed_alloc_leak(stdout);
	return runtime_error ? EXIT_FAILURE : EXIT_SUCCESS;
}

uint8_t* load_files(const uint8_t* paths) {

	if (!paths) return NULL;
	FILE* f__ = fopen((const char*)paths, "rb");
	if (!f__) return NULL;
	if (fseek(f__, 0, SEEK_END) != 0) {
		fclose(f__);
		return NULL;
	}
	long file_size = ftell(f__);
	if (file_size < 0 || fseek(f__, 0, SEEK_SET) != 0) {
		fclose(f__);
		return NULL;
	}
	size_t size_ = (size_t)file_size;
	uint8_t* buf = smart_malloc(uint8_t, size_ + 1);
	if (!buf) {
		fclose(f__);
		return NULL;
	}
	if (fread(buf, sizeof(uint8_t), size_, f__) != size_) {
		s_free(buf);
		fclose(f__);
		return NULL;
	}
	buf[size_] = '\0';
	fclose(f__);
	if (size_ >= 3 && buf[0] == 0xef && buf[1] == 0xbb && buf[2] == 0xbf)
		memmove(buf, buf + 3, size_ - 2);
	return buf;
}

uint8_t* insert_std_code(uint8_t* buf) {
	if (!buf) return NULL;
	const char std_lists[] = "using::event<\"system\">;";
	size_t len_ =
		safety_strlen(buf);
	uint8_t* new_ = smart_realloc(uint8_t, buf, len_ + sizeof(std_lists)
	);
	if (!new_) return NULL;
	memcpy(new_ + len_, std_lists, sizeof(std_lists));
	return new_;
}
