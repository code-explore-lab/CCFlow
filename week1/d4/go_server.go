package main 

import (
	"fmt"
	"net/http"
)
func handler(w http.ResponseWriter, r *http.Request) {
	w.Write([]byte("helo go http"))
}
func main() {
	http.HandleFunc("/", handler)
	fmt.Println("listening on 127.0.0.1:9090")
	err := http.ListenAndServe("127.0.0.1:9090", nil)
	if err != nil {
		fmt.Println("err: ", err)
	}
}