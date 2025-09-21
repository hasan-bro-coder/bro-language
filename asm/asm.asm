	.file	"main.c"
	.text
	.globl	_make_token
	.def	_make_token;	.scl	2;	.type	32;	.endef
_make_token:
LFB18:
	.cfi_startproc
	pushl	%ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	movl	%esp, %ebp
	.cfi_def_cfa_register 5
	subl	$40, %esp
	movl	$8, (%esp)
	call	_malloc
	movl	%eax, -12(%ebp)
	movl	-12(%ebp), %eax
	movl	8(%ebp), %edx
	movl	%edx, (%eax)
	movl	-12(%ebp), %eax
	movl	12(%ebp), %edx
	movl	%edx, 4(%eax)
	movl	-12(%ebp), %eax
	leave
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE18:
	.section .rdata,"dr"
LC0:
	.ascii "Expr\0"
LC1:
	.ascii "Int\0"
LC2:
	.ascii "Str\0"
LC3:
	.ascii "%-16s %s\12\0"
	.text
	.globl	_parr
	.def	_parr;	.scl	2;	.type	32;	.endef
_parr:
LFB19:
	.cfi_startproc
	pushl	%ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	movl	%esp, %ebp
	.cfi_def_cfa_register 5
	subl	$40, %esp
	movl	$10, (%esp)
	call	_putchar
	movl	$0, -12(%ebp)
	jmp	L4
L6:
	movl	-12(%ebp), %eax
	leal	0(,%eax,4), %edx
	movl	8(%ebp), %eax
	addl	%edx, %eax
	movl	(%eax), %eax
	testl	%eax, %eax
	je	L5
	movl	-12(%ebp), %eax
	leal	0(,%eax,4), %edx
	movl	8(%ebp), %eax
	addl	%edx, %eax
	movl	(%eax), %eax
	movl	4(%eax), %eax
	testl	%eax, %eax
	je	L5
	movl	$LC0, -24(%ebp)
	movl	$LC1, -20(%ebp)
	movl	$LC2, -16(%ebp)
	movl	-12(%ebp), %eax
	leal	0(,%eax,4), %edx
	movl	8(%ebp), %eax
	addl	%edx, %eax
	movl	(%eax), %eax
	movl	(%eax), %eax
	movl	-24(%ebp,%eax,4), %edx
	movl	-12(%ebp), %eax
	leal	0(,%eax,4), %ecx
	movl	8(%ebp), %eax
	addl	%ecx, %eax
	movl	(%eax), %eax
	movl	4(%eax), %eax
	movl	%edx, 8(%esp)
	movl	%eax, 4(%esp)
	movl	$LC3, (%esp)
	call	_printf
L5:
	addl	$1, -12(%ebp)
L4:
	movl	-12(%ebp), %eax
	cmpl	12(%ebp), %eax
	jl	L6
	nop
	leave
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE19:
	.section .rdata,"dr"
LC4:
	.ascii "+\0"
LC5:
	.ascii "-\0"
LC6:
	.ascii "*\0"
LC7:
	.ascii "/\0"
	.text
	.globl	_Lexer
	.def	_Lexer;	.scl	2;	.type	32;	.endef
_Lexer:
LFB20:
	.cfi_startproc
	pushl	%ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	movl	%esp, %ebp
	.cfi_def_cfa_register 5
	pushl	%ebx
	subl	$36, %esp
	.cfi_offset 3, -12
	movl	$80, (%esp)
	call	_malloc
	movl	%eax, -16(%ebp)
	movl	12(%ebp), %eax
	movl	$0, (%eax)
	movl	$0, -12(%ebp)
	jmp	L8
L25:
	movl	8(%ebp), %eax
	movl	8(%eax), %edx
	movl	-12(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	subl	$34, %eax
	cmpl	$13, %eax
	ja	L9
	movl	L11(,%eax,4), %eax
	jmp	*%eax
	.section .rdata,"dr"
	.align 4
L11:
	.long	L10
	.long	L18
	.long	L9
	.long	L9
	.long	L9
	.long	L9
	.long	L9
	.long	L9
	.long	L13
	.long	L14
	.long	L9
	.long	L15
	.long	L9
	.long	L16
	.text
L14:
	movl	12(%ebp), %eax
	movl	(%eax), %eax
	leal	1(%eax), %ecx
	movl	12(%ebp), %edx
	movl	%ecx, (%edx)
	leal	0(,%eax,4), %edx
	movl	-16(%ebp), %eax
	leal	(%edx,%eax), %ebx
	movl	$LC4, 4(%esp)
	movl	$0, (%esp)
	call	_make_token
	movl	%eax, (%ebx)
	jmp	L17
L15:
	movl	12(%ebp), %eax
	movl	(%eax), %eax
	leal	1(%eax), %ecx
	movl	12(%ebp), %edx
	movl	%ecx, (%edx)
	leal	0(,%eax,4), %edx
	movl	-16(%ebp), %eax
	leal	(%edx,%eax), %ebx
	movl	$LC5, 4(%esp)
	movl	$0, (%esp)
	call	_make_token
	movl	%eax, (%ebx)
	jmp	L17
L13:
	movl	12(%ebp), %eax
	movl	(%eax), %eax
	leal	1(%eax), %ecx
	movl	12(%ebp), %edx
	movl	%ecx, (%edx)
	leal	0(,%eax,4), %edx
	movl	-16(%ebp), %eax
	leal	(%edx,%eax), %ebx
	movl	$LC6, 4(%esp)
	movl	$0, (%esp)
	call	_make_token
	movl	%eax, (%ebx)
	addl	$1, -12(%ebp)
	jmp	L17
L16:
	movl	12(%ebp), %eax
	movl	(%eax), %eax
	leal	1(%eax), %ecx
	movl	12(%ebp), %edx
	movl	%ecx, (%edx)
	leal	0(,%eax,4), %edx
	movl	-16(%ebp), %eax
	leal	(%edx,%eax), %ebx
	movl	$LC7, 4(%esp)
	movl	$0, (%esp)
	call	_make_token
	movl	%eax, (%ebx)
	jmp	L17
L19:
	addl	$1, -12(%ebp)
L18:
	movl	8(%ebp), %eax
	movl	8(%eax), %edx
	movl	-12(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	cmpb	$10, %al
	jne	L19
	jmp	L17
L10:
	movl	$16, (%esp)
	call	_cstr
	movl	%eax, -20(%ebp)
	jmp	L20
L21:
	addl	$1, -12(%ebp)
	movl	8(%ebp), %eax
	movl	8(%eax), %edx
	movl	-12(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	movl	%eax, 4(%esp)
	movl	-20(%ebp), %eax
	movl	%eax, (%esp)
	call	_ach
L20:
	movl	8(%ebp), %eax
	movl	8(%eax), %eax
	movl	-12(%ebp), %edx
	addl	$1, %edx
	addl	%edx, %eax
	movzbl	(%eax), %eax
	cmpb	$34, %al
	jne	L21
	addl	$1, -12(%ebp)
	movl	12(%ebp), %eax
	movl	(%eax), %eax
	leal	1(%eax), %ecx
	movl	12(%ebp), %edx
	movl	%ecx, (%edx)
	leal	0(,%eax,4), %edx
	movl	-16(%ebp), %eax
	leal	(%edx,%eax), %ebx
	movl	-20(%ebp), %eax
	movl	8(%eax), %eax
	movl	%eax, (%esp)
	call	_strdup
	movl	%eax, 4(%esp)
	movl	$2, (%esp)
	call	_make_token
	movl	%eax, (%ebx)
	movl	-20(%ebp), %eax
	movl	%eax, (%esp)
	call	_rstr
	jmp	L17
L9:
	movl	8(%ebp), %eax
	movl	8(%eax), %edx
	movl	-12(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	subl	$48, %eax
	cmpl	$9, %eax
	ja	L27
	movl	$16, (%esp)
	call	_cstr
	movl	%eax, -24(%ebp)
	movl	8(%ebp), %eax
	movl	8(%eax), %edx
	movl	-12(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	movl	%eax, 4(%esp)
	movl	-24(%ebp), %eax
	movl	%eax, (%esp)
	call	_ach
	jmp	L23
L24:
	addl	$1, -12(%ebp)
	movl	8(%ebp), %eax
	movl	8(%eax), %edx
	movl	-12(%ebp), %eax
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	movl	%eax, 4(%esp)
	movl	-24(%ebp), %eax
	movl	%eax, (%esp)
	call	_ach
L23:
	movl	8(%ebp), %eax
	movl	8(%eax), %eax
	movl	-12(%ebp), %edx
	addl	$1, %edx
	addl	%edx, %eax
	movzbl	(%eax), %eax
	movsbl	%al, %eax
	subl	$48, %eax
	cmpl	$9, %eax
	jbe	L24
	movl	12(%ebp), %eax
	movl	(%eax), %eax
	leal	1(%eax), %ecx
	movl	12(%ebp), %edx
	movl	%ecx, (%edx)
	leal	0(,%eax,4), %edx
	movl	-16(%ebp), %eax
	leal	(%edx,%eax), %ebx
	movl	-24(%ebp), %eax
	movl	8(%eax), %eax
	movl	%eax, (%esp)
	call	_strdup
	movl	%eax, 4(%esp)
	movl	$1, (%esp)
	call	_make_token
	movl	%eax, (%ebx)
	movl	-24(%ebp), %eax
	movl	%eax, (%esp)
	call	_rstr
L27:
	nop
L17:
	addl	$1, -12(%ebp)
L8:
	movl	8(%ebp), %eax
	movl	4(%eax), %eax
	cmpl	-12(%ebp), %eax
	jg	L25
	movl	-16(%ebp), %eax
	addl	$36, %esp
	popl	%ebx
	.cfi_restore 3
	popl	%ebp
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE20:
	.def	___main;	.scl	2;	.type	32;	.endef
	.section .rdata,"dr"
LC8:
	.ascii "r\0"
LC9:
	.ascii "code.ec\0"
LC10:
	.ascii "Error opening file!\0"
	.text
	.globl	_main
	.def	_main;	.scl	2;	.type	32;	.endef
_main:
LFB21:
	.cfi_startproc
	pushl	%ebp
	.cfi_def_cfa_offset 8
	.cfi_offset 5, -8
	movl	%esp, %ebp
	.cfi_def_cfa_register 5
	andl	$-16, %esp
	subl	$48, %esp
	call	___main
	movl	$LC8, 4(%esp)
	movl	$LC9, (%esp)
	call	_fopen
	movl	%eax, 36(%esp)
	cmpl	$0, 36(%esp)
	jne	L29
	movl	$LC10, (%esp)
	call	_puts
	movl	$1, %eax
	jmp	L35
L29:
	movl	$1024, (%esp)
	call	_cstr
	movl	%eax, 32(%esp)
	movl	$0, 44(%esp)
	jmp	L31
L32:
	leal	24(%esp), %eax
	movl	%eax, 4(%esp)
	movl	32(%esp), %eax
	movl	%eax, (%esp)
	call	_astr
	addl	$1, 44(%esp)
L31:
	movl	36(%esp), %eax
	movl	%eax, 8(%esp)
	movl	$4, 4(%esp)
	leal	24(%esp), %eax
	movl	%eax, (%esp)
	call	_fgets
	testl	%eax, %eax
	jne	L32
	movl	36(%esp), %eax
	movl	%eax, (%esp)
	call	_fclose
	movl	$0, 20(%esp)
	leal	20(%esp), %eax
	movl	%eax, 4(%esp)
	movl	32(%esp), %eax
	movl	%eax, (%esp)
	call	_Lexer
	movl	%eax, 28(%esp)
	movl	20(%esp), %eax
	movl	%eax, 4(%esp)
	movl	28(%esp), %eax
	movl	%eax, (%esp)
	call	_parr
	movl	$0, 40(%esp)
	jmp	L33
L34:
	movl	40(%esp), %eax
	leal	0(,%eax,4), %edx
	movl	28(%esp), %eax
	addl	%edx, %eax
	movl	(%eax), %eax
	movl	%eax, (%esp)
	call	_free
	addl	$1, 40(%esp)
L33:
	movl	20(%esp), %eax
	cmpl	%eax, 40(%esp)
	jl	L34
	movl	28(%esp), %eax
	movl	%eax, (%esp)
	call	_free
	movl	32(%esp), %eax
	movl	%eax, (%esp)
	call	_rstr
	movl	$0, %eax
L35:
	leave
	.cfi_restore 5
	.cfi_def_cfa 4, 4
	ret
	.cfi_endproc
LFE21:
	.ident	"GCC: (MinGW.org GCC-6.3.0-1) 6.3.0"
	.def	_malloc;	.scl	2;	.type	32;	.endef
	.def	_putchar;	.scl	2;	.type	32;	.endef
	.def	_printf;	.scl	2;	.type	32;	.endef
	.def	_cstr;	.scl	2;	.type	32;	.endef
	.def	_ach;	.scl	2;	.type	32;	.endef
	.def	_strdup;	.scl	2;	.type	32;	.endef
	.def	_rstr;	.scl	2;	.type	32;	.endef
	.def	_fopen;	.scl	2;	.type	32;	.endef
	.def	_puts;	.scl	2;	.type	32;	.endef
	.def	_astr;	.scl	2;	.type	32;	.endef
	.def	_fgets;	.scl	2;	.type	32;	.endef
	.def	_fclose;	.scl	2;	.type	32;	.endef
	.def	_free;	.scl	2;	.type	32;	.endef
