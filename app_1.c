#include "sce_lexer.h"
#include "sce_parser.h"
#include "sce_ast_debug.h"
#include "sce_ir.h"
#include "sce_ir_debug.h"
#include "sce_run.h"
#include "scb_file_process.h"
#include "sce_speed_alloc.h"
#include "sce_speed_alloc_leak.h"
uint8_t* load_files(const uint8_t* paths);
uint8_t* insert_std_code(uint8_t* buf);
FILE * open_sce_system_call_std_file(const int64_t arg_){
	const FILE * std_files[]={stdin, stdout, stderr, NULL};
	return std_files[arg_];
}
FILE * open_sce_system_call_file(const uint8_t * filename_, const uint8_t * mode_){
	return fopen(filename_, mode_);
}
void open_sce_system_call(){

}

int main(int argc, char** argv) {
	printf("<----SCE LANGUAGE---->\n");
	if (argc > 3) {
		fprintf(stderr, "Usage: %s [script.sce] [event]\n", argv[0]);
		return EXIT_FAILURE;
	}
	const char* script_path = argc > 1 ? argv[1] : "test.sce";
	const char* event_name = argc > 2 ? argv[2] : "EVENT1";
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

	Sce_Lexer_Token_Lists sce_lex = start_lexer_sce(buf);

	Sce_Ast_Node* sce_ast = start_build_sce_ast(&sce_lex);
	s_free(buf);
	delete_lexer_sce_lists(&sce_lex);
	if (!sce_ast) {
		fprintf(stderr, "Failed to parse script: %s\n", script_path);
		return EXIT_FAILURE;
	}
	bool ir_is_error = false;
	start_print_ast_debug(sce_ast);

	Sce_Binary_Section ir = sce_start_build_binary_run_code(&ir_is_error, sce_ast);

	delete_sce_ast_node(sce_ast);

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
	Sce_VM_Context vm_context;
	start_sce_vm_context(&vm_context, ir);

	do{

		run_sce_vm_context(&vm_context.ctx_, (const uint8_t*)event_name);
		int i;
		printf("\n\nend(True : False, 1 : 0) => ");
		scanf("%d", &i);
		if(i) break;
		sce_rflush(stdin);
	}while(1);
	bool runtime_error = vm_context.ctx_.ctx_status.vm_error_status.error_str != NULL;
	create_bc_file(&ir, "test.scb");
	delete_sce_binary_instructions(&ir);
	run_vm_context_symbol(&vm_context.ctx_);
	delete_run_vm_ctx(&vm_context.ctx_);
	//printf("%d\n", sce_speed_alloc_leak());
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