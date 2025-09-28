//Name : Harrison Reed

#include <ostream>
#include "3ac.hpp"

size_t stackPushes = 0;

namespace a_lang{

void IRProgram::allocGlobals(){
	//Choose a label for each global
	for(Opd * thisGlobal : globalSyms()){

		thisGlobal->setMemoryLoc("glob_" + thisGlobal->getName());
	}

	//TODO(Implement me)
}

void IRProgram::datagenX64(std::ostream& out){

	out << ".global main\n";
	out << ".data\n";

	//Write out each global
	for(Opd * thisGlobal : globalSyms()){
		if(!thisGlobal->isFunction()){
		out << thisGlobal->getMemoryLoc() << ": ";
		out << ".quad 0\n";
		}
	}

	for(auto entry : strings){
		out << entry.first->getName() << ": ";
		out << ".asciz ";
		out << entry.second;
		out << "\n";
	}
	//Put this directive after you write out strings
	// so that everything is aligned to a quadword value
	// again
	out << ".align 8\n";

}

void IRProgram::toX64(std::ostream& out){
	allocGlobals();
	datagenX64(out);
	
	// Iterate over each procedure and codegen it
	out << ".text\n";
	//use init to allocate globals
	init->toX64(out);
	for(Procedure * proc : *procs){
		proc->toX64(out);
	}
	//TODO(Implement me)
}

void Procedure::allocLocals(){
	//Allocate space for locals
	size_t currentOffset = 16;
	size_t currentIndex = 1;
	// Iterate over each procedure and codegen it


	for(auto formal : formals){
		if(currentIndex < 7){
		currentOffset += formal->getWidth();
		formal->setMemoryLoc("-" + std::to_string(currentOffset) + "(%rbp)");
		}else{
			formal->setMemoryLoc(std::to_string((8*(formals.size() - currentIndex)))+ "(%rbp)");
		}
		currentIndex++;
	}

	for(auto entry : locals){
		SymOpd * thisLocal = entry.second;
		currentOffset += thisLocal->getWidth();
		thisLocal->setMemoryLoc("-" + std::to_string(currentOffset) + "(%rbp)");
	}

	for(auto temp : temps){
		currentOffset += temp->getWidth();
		temp->setMemoryLoc("-" + std::to_string(currentOffset) + "(%rbp)");
	}
	//TODO(Implement me)
}

void Procedure::toX64(std::ostream& out){
	//Allocate all locals
	allocLocals();

	enter->codegenLabels(out);
	enter->codegenX64(out);
	out << "#Fn body " << myName << "\n";
	//check if in main, if so call init so we can allocate the globals
	if(myName == "main"){
		out << "callq fun_init\n";
	}
	for (auto quad : *bodyQuads){
		quad->codegenLabels(out);
		out << "#" << quad->toString() << "\n";
		quad->codegenX64(out);
	}
	out << "#End Fn body " << myName << "\n";
	leave->codegenLabels(out);
	leave->codegenX64(out);
}

void Quad::codegenLabels(std::ostream& out){
	if (labels.empty()){ return; }

	size_t numLabels = labels.size();
	size_t labelIdx = 0;
	for ( Label * label : labels){
		out << label->getName() << ": ";
		if (labelIdx != numLabels - 1){ out << "\n"; }
		labelIdx++;
	}
}

void BinOpQuad::codegenX64(std::ostream& out){
	src1->genLoadVal(out, A);
	src2->genLoadVal(out, B);
	switch(opr){
		case BinOp::ADD64:
			out << "addq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::SUB64:
			out << "subq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::MULT64:
			out << "imulq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::DIV64:
			out << src1->getMovOp() << " " << src1->getReg(A) << ", %rax\n";
			out << "cqto\n";
			out << "idivq " << src2->getReg(B) << "\n";
			out << "movq %rax, " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::AND64:
			out << "andq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::OR64:
			out << "orq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::NEQ64:
			//clear the store register
			out << "xorq %rdx, %rdx\n";
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setne %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::EQ64:
			//clear the store register
			out << "xorq %rdx, %rdx\n";
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "sete %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::GT64:
			//clear the store register
			out << "xorq %rdx, %rdx\n";
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "seta %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::GTE64:
			//clear the store register
			out << "xorq %rdx, %rdx\n";
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setae %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::LT64:
			//clear the store register
			out << "xorq %rdx, %rdx\n";
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setb %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::LTE64:
			//clear the store register
			out << "xorq %rdx, %rdx\n";
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setbe %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::NEQ8:
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setne %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::EQ8:
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "sete %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::GT8:
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "seta %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::GTE8:
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setae %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::LT8:
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setb %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::LTE8:
			out << "cmpq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			//set the if not equal and store it
			out << "setbe %dl\n";
			dst->genStoreVal(out, D);
			break;
		case BinOp::ADD8:
			out << "addq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::SUB8:
			out << "subq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::MULT8:
			out << "imulq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::DIV8:
			out << src1->getMovOp() << " " << src1->getReg(A) << ", %rax\n";
			out << "cqto\n";
			out << "idivq " << src2->getReg(B) << "\n";
			out << "movq %rax, " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::AND8:
			out << "andq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case BinOp::OR8:
			out << "orq " << src2->getReg(B) << ", " << src1->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		default:
			throw new InternalError("Bad binop");
			break;
	}
	

	
	out << "#End of " << this->toString() << "\n";
}

void UnaryOpQuad::codegenX64(std::ostream& out){
	src->genLoadVal(out, A);
	switch(op){
		case NEG64:
			out << "negq " << src->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case NEG8:
			out << "negb " << src->getReg(A) << "\n";
			dst->genStoreVal(out, A);
			break;
		case NOT64:
			out << "test " << src->getReg(A) << "," << src->getReg(A) << "\n";
			out << "sete %al\n";
			dst->genStoreVal(out, A);
			break;
		case NOT8:
			out << "test " << src->getReg(A) << "," << src->getReg(A) << "\n";
			out << "sete %al\n";
			dst->genStoreVal(out, A);
			break;
		default:
			break;
	}
	out << "#End of " << this->toString() << "\n";
}

void AssignQuad::codegenX64(std::ostream& out){
	src->genLoadVal(out, A);
	dst->genStoreVal(out, A);
	out << "#End of " << this->toString() << "\n";
}

void ReadQuad::codegenX64(std::ostream& out){
	if(myDstType->isInt()){
		out << "call getInt\n";
	} else if(myDstType->isBool()){
		out << "call getBool\n";
	}
	myDst->genStoreVal(out, A);
	out << "#End of " << this->toString() << "\n";
}

void WriteQuad::codegenX64(std::ostream& out){
	mySrc->genLoadVal(out, A);
	out << mySrc->getMovOp() << " " << mySrc->getReg(A) << ", %rdi\n";
	if(mySrcType->isInt()){
		out << "call printInt\n";
	} else if(mySrcType->isBool()){
		out << "call printBool\n";
	} else if(mySrcType->isString()){
		out << "call printString\n";
	}
	out << "#End of " << this->toString() << "\n";
	//TODO(Implement me)
}

void GotoQuad::codegenX64(std::ostream& out){
	out << "jmp " << tgt->getName() << "\n";
	out << "#End of " << this->toString() << "\n";
}

void IfzQuad::codegenX64(std::ostream& out){
	out << "cmpq $0, " << cnd->getMemoryLoc() << "\n";
	out << "je " << tgt->getName() << "\n";
	out << "#End of " << this->toString() << "\n";
	//TODO(Implement me)
}

void NopQuad::codegenX64(std::ostream& out){
	out << "nop" << "\n";
}

void CallQuad::codegenX64(std::ostream& out){
	if(this->sym->getKind() == FN){
		out << "call fun_" << this->sym->getName() << "\n";
	} else {
		out << "call " << this->sym->getName() << "\n";
	}
	//clean up the stack
	std::string temp = std::to_string(stackPushes * 8);
	out << "addq $" + temp + ", %rsp\n";
	out << "#End of " << this->toString() << "\n";
	//reset the stack pushes for new calls
	stackPushes = 0;
}

void EnterQuad::codegenX64(std::ostream& out){
	out << "\n#Start of function (" + myProc->getName() +") prologue\n";
	out << "pushq %rbp\n";
	out << "movq %rsp, %rbp\n";
	out << "addq $16, %rbp\n";
	out << "subq $" << myProc->arSize() << ", %rsp\n";
	out << "#End of function (" + myProc->getName() +") prologue\n";
	//TODO(Implement me)
}

void LeaveQuad::codegenX64(std::ostream& out){
	out << "\n#Start of function (" + myProc->getName() +") epilouge\n";
	out << "addq $" << myProc->arSize() << ", %rsp\n";
	out << "popq %rbp\n";
	out << "retq\n";
	out << "#End of function (" + myProc->getName() +") epilouge\n";
}

void SetArgQuad::codegenX64(std::ostream& out){

	switch(this->getIndex()){
		case 1:
			opd->genLoadVal(out, DI);
			break;
		case 2:
			opd->genLoadVal(out, SI);
			break;
		case 3:
			opd->genLoadVal(out, D);
			break;
		case 4:
			opd->genLoadVal(out, C);
			break;
		case 5:
			opd->genLoadVal(out, r8);
			break;
		case 6:
			opd->genLoadVal(out, r9);
			break;
		default:
			opd->genLoadVal(out, r12);
			out << "pushq " << opd->getReg(r12) << "\n";
			stackPushes++;
	}

	out << "#End of " << this->toString() << "\n";
}

void GetArgQuad::codegenX64(std::ostream& out){
	switch(this->getIndex()){
		case 1:
			opd->genStoreVal(out, DI);
			break;
		case 2:
			opd->genStoreVal(out, SI);
			break;
		case 3:
			opd->genStoreVal(out, D);
			break;
		case 4:
			opd->genStoreVal(out, C);
			break;
		case 5:
			opd->genStoreVal(out, r8);
			break;
		case 6:
			opd->genStoreVal(out, r9);
			break;
		default:
			break;
		
	}
	out << "#End of " << this->toString() << "\n";
}

void SetRetQuad::codegenX64(std::ostream& out){
	opd->genLoadVal(out, A);
	out << "#End of " << this->toString() << "\n";
	//out << "movq " << opd->getReg(A) << ", %rax\n";
}

void GetRetQuad::codegenX64(std::ostream& out){
	opd->genStoreVal(out, A);
	out << "#End of " << this->toString() << "\n";
}

void LocQuad::codegenX64(std::ostream& out){
	TODO(Implement me)
}

void SymOpd::genLoadVal(std::ostream& out, Register reg){
	out << getMovOp() << " " << getMemoryLoc() << ", " << getReg(reg) << "\n";
}

void SymOpd::genStoreVal(std::ostream& out, Register reg){
	out << getMovOp() << " " << getReg(reg) << ", " << getMemoryLoc() << "\n";
	//TODO(Implement me)
}

void SymOpd::genLoadAddr(std::ostream& out, Register reg) {
	out << getMovOp() << " " << getMemoryLoc() << ", " << getReg(reg) << "\n";
}
void AuxOpd::genLoadVal(std::ostream& out, Register reg){
	out << getMovOp() << " " << getMemoryLoc() << ", " << getReg(reg) << "\n";
}

void AuxOpd::genStoreVal(std::ostream& out, Register reg){
	out << getMovOp() << " " << getReg(reg) << ", " << getMemoryLoc() << "\n";
}
void AuxOpd::genLoadAddr(std::ostream& out, Register reg){
	out << getMovOp() << " " << getMemoryLoc() << ", " << getReg(reg) << "\n";
}

//Not sure if these are the right way to implement since locs are not in this version of a
//So no way to test them
void AddrOpd::genStoreVal(std::ostream& out, Register reg){
	out << getMovOp() << " " << getReg(reg) << ", (" << getMemoryLoc() << ")\n";
}

void AddrOpd::genLoadVal(std::ostream& out, Register reg){
	out << getMovOp() << " (" << getMemoryLoc() << "), " << getReg(reg) << "\n";
}

void AddrOpd::genStoreAddr(std::ostream& out, Register reg){
	out << getMovOp() << " " << getReg(reg) << ", " << getMemoryLoc() << "\n";
}

void AddrOpd::genLoadAddr(std::ostream & out, Register reg){
	out << getMovOp() << " " << getMemoryLoc() << ", " << getReg(reg) << "\n";
}

void LitOpd::genLoadVal(std::ostream & out, Register reg){
	out << getMovOp() << " $" << val << ", " << getReg(reg) << "\n";
}

}
