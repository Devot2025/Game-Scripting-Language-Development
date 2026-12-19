using::dl_sys<"link/libsceglfw">

name GLFW_EVENT{
	obj glfw_init(obj w___, obj h___, obj n___) link libsceglfw::glfw_init; 
    obj glfw_delete(obj o___) link libsceglfw::glfw_delete;
}