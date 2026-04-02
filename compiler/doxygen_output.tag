<?xml version='1.0' encoding='UTF-8' standalone='yes' ?>
<tagfile doxygen_version="1.16.1">
  <compound kind="file">
    <name>ARMBackend.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/ARM/</path>
    <filename>ARMBackend_8cpp.html</filename>
    <includes id="ARMBackend_8h" name="ARMBackend.h" local="yes" import="no" module="no" objc="no">ARMBackend.h</includes>
    <includes id="IR_8h" name="IR.h" local="yes" import="no" module="no" objc="no">../../IR.h</includes>
  </compound>
  <compound kind="file">
    <name>ARMBackend.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/ARM/</path>
    <filename>ARMBackend_8h.html</filename>
    <includes id="Backend_8h" name="Backend.h" local="yes" import="no" module="no" objc="no">../Backend.h</includes>
    <class kind="class">ARMBackend</class>
  </compound>
  <compound kind="file">
    <name>Backend.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/</path>
    <filename>Backend_8h.html</filename>
    <includes id="type_8h" name="type.h" local="yes" import="no" module="no" objc="no">../type.h</includes>
    <class kind="class">Backend</class>
    <member kind="enumeration">
      <type></type>
      <name>Operation</name>
      <anchorfile>Backend_8h.html</anchorfile>
      <anchor>aa8f137f19095e0bdcf4f521e901f88bb</anchor>
      <arglist></arglist>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbacd9c08be3f7773d4090ad3cb75c86889">ldconst</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba12cba3ee81cf4a793796a51b6327c678">copy</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbaf24c2c15b9d03797c6874986a8d19516">neg</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba3870b99bc7d3e82e23296558b0741457">not_</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba34ec78fcc91ffb1e54cd85e4a0924332">add</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba8a68dc3e925eacf92633be230722a140">sub</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba353942263d1bedfbe06b7bfa78226253">mul</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba38696558dc98494c08d951c052900a2a">div</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbaad148a3ca8bd0ef3b48c52454c493ec5">mod</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba574ff4699083ce51de0dabcfad5edc4c">band</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba597e592d65a2f3814020cbdf7e9e522a">bor</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba283ea8e85a88d5c10260c913aa247a1a">bxor</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba87cf962b35146c21d0dd7f84594662b6">land</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbad8ce24ae7dd4b1c9e167ea9b40693300">lor</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba384e681b625aadeb1c6a812d97faeb24">cmp_eq</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba810bff287a4d03880125b2f9e5c19fe8">cmp_ne</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba6be1d14383ade36e6d432fa988d4c9fe">cmp_lt</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba79e24a23f59b072f5cd1125bad1bbf5a">cmp_le</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbaadcc0045f0f76070a4630ae124eaee69">cmp_gt</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba9f979989c810fcb2ff09e722b5bf1875">cmp_ge</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba2cb9df9898e55fd0ad829dc202ddbd1c">ret</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba53b9e9679a8ea25880376080b76f98ad">call</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbaeca07335a33c5aeb5e1bc7c98b4b9d80">param</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbae8cd2253a5f282c1608ff8bf00416b38">addr_of</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba0d88c6024b1c7838ba9fede1d85feeca">deref_read</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba198d9c23ada4f5b31b00e151afe6539e">deref_write</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba172803def4e5b0d62294c4af22ff208a">array_read</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba3fe2041efef9d45731b3fb646e18a690">array_write</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba234c36253ed5b4b6a2edaa4f3e75c2a7">int_to_double</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba802d6769e374d18c00bd605c9e154adb">double_to_int</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bba0f4893f307cb7c59f6de5c77ebfabcec">char_to_double</enumvalue>
      <enumvalue file="Backend_8h.html" anchor="aa8f137f19095e0bdcf4f521e901f88bbaec81479ad6523a4cc7cf51011beb17a2">char_to_int</enumvalue>
    </member>
  </compound>
  <compound kind="file">
    <name>X86_64Backend.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/x86_64/</path>
    <filename>X86__64Backend_8cpp.html</filename>
    <includes id="X86__64Backend_8h" name="X86_64Backend.h" local="yes" import="no" module="no" objc="no">X86_64Backend.h</includes>
    <includes id="IR_8h" name="IR.h" local="yes" import="no" module="no" objc="no">../../IR.h</includes>
  </compound>
  <compound kind="file">
    <name>X86_64Backend.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/x86_64/</path>
    <filename>X86__64Backend_8h.html</filename>
    <includes id="Backend_8h" name="Backend.h" local="yes" import="no" module="no" objc="no">../Backend.h</includes>
    <class kind="class">X86_64Backend</class>
  </compound>
  <compound kind="file">
    <name>CheckVisitor.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>CheckVisitor_8cpp.html</filename>
    <includes id="CheckVisitor_8h" name="CheckVisitor.h" local="yes" import="no" module="no" objc="no">CheckVisitor.h</includes>
    <member kind="function" static="yes">
      <type>static int</type>
      <name>evalConstantExprForCase</name>
      <anchorfile>CheckVisitor_8cpp.html</anchorfile>
      <anchor>a712699ff9dfd20dd05fdb0180d0db12d</anchor>
      <arglist>(ifccParser::ExprContext *ctx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static bool</type>
      <name>isConstantExprForCase</name>
      <anchorfile>CheckVisitor_8cpp.html</anchorfile>
      <anchor>aa505056419fd7731c996334a3bbdd59a</anchor>
      <arglist>(ifccParser::ExprContext *ctx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static bool</type>
      <name>isZeroLiteral</name>
      <anchorfile>CheckVisitor_8cpp.html</anchorfile>
      <anchor>aef1488fd0ecb429d00e19b9dd0358a4b</anchor>
      <arglist>(ifccParser::ExprContext *ctx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Type</type>
      <name>parseReturnType</name>
      <anchorfile>CheckVisitor_8cpp.html</anchorfile>
      <anchor>a5229988b2ebdec061cf3bb2475d261fa</anchor>
      <arglist>(ifccParser::Return_typeContext *retCtx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Type</type>
      <name>parseType</name>
      <anchorfile>CheckVisitor_8cpp.html</anchorfile>
      <anchor>a1cb9e65a16b59d3f6277318602f4cb4b</anchor>
      <arglist>(ifccParser::TypeContext *typeCtx)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>CheckVisitor.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>CheckVisitor_8h.html</filename>
    <includes id="type_8h" name="type.h" local="yes" import="no" module="no" objc="no">type.h</includes>
    <includes id="SymbolTable_8h" name="SymbolTable.h" local="yes" import="no" module="no" objc="no">SymbolTable.h</includes>
    <class kind="class">CheckVisitor</class>
    <class kind="struct">CheckVisitor::FuncSignature</class>
  </compound>
  <compound kind="file">
    <name>IR.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>IR_8cpp.html</filename>
    <includes id="IR_8h" name="IR.h" local="yes" import="no" module="no" objc="no">IR.h</includes>
  </compound>
  <compound kind="file">
    <name>IR.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>IR_8h.html</filename>
    <includes id="type_8h" name="type.h" local="yes" import="no" module="no" objc="no">type.h</includes>
    <includes id="SymbolTable_8h" name="SymbolTable.h" local="yes" import="no" module="no" objc="no">SymbolTable.h</includes>
    <includes id="Backend_8h" name="Backend.h" local="yes" import="no" module="no" objc="no">backend/Backend.h</includes>
    <class kind="class">BasicBlock</class>
    <class kind="class">CFG</class>
    <class kind="class">IRInstr</class>
  </compound>
  <compound kind="file">
    <name>IRGenVisitor.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>IRGenVisitor_8cpp.html</filename>
    <includes id="IRGenVisitor_8h" name="IRGenVisitor.h" local="yes" import="no" module="no" objc="no">IRGenVisitor.h</includes>
    <member kind="define">
      <type>#define</type>
      <name>VISIT_STR</name>
      <anchorfile>IRGenVisitor_8cpp.html</anchorfile>
      <anchor>aa1283146a35cb39ed7b157999a00fbfc</anchor>
      <arglist>(expr_ctx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static int</type>
      <name>evaluateConstExpr</name>
      <anchorfile>IRGenVisitor_8cpp.html</anchorfile>
      <anchor>a3fe4101b97aa1081aad25171e4bfaee2</anchor>
      <arglist>(ifccParser::ExprContext *ctx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Type</type>
      <name>parseReturnTypeFromContext</name>
      <anchorfile>IRGenVisitor_8cpp.html</anchorfile>
      <anchor>a2a5ff8ea1697576e1f83278b8438ef37</anchor>
      <arglist>(ifccParser::Return_typeContext *retCtx)</arglist>
    </member>
    <member kind="function" static="yes">
      <type>static Type</type>
      <name>parseTypeFromContext</name>
      <anchorfile>IRGenVisitor_8cpp.html</anchorfile>
      <anchor>a351db0a750e8ac6669d824ebb9331c2a</anchor>
      <arglist>(ifccParser::TypeContext *typeCtx)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>IRGenVisitor.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>IRGenVisitor_8h.html</filename>
    <includes id="IR_8h" name="IR.h" local="yes" import="no" module="no" objc="no">IR.h</includes>
    <includes id="CheckVisitor_8h" name="CheckVisitor.h" local="yes" import="no" module="no" objc="no">CheckVisitor.h</includes>
    <class kind="class">IRGenVisitor</class>
  </compound>
  <compound kind="file">
    <name>main.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>main_8cpp.html</filename>
    <includes id="IRGenVisitor_8h" name="IRGenVisitor.h" local="yes" import="no" module="no" objc="no">IRGenVisitor.h</includes>
    <includes id="CheckVisitor_8h" name="CheckVisitor.h" local="yes" import="no" module="no" objc="no">CheckVisitor.h</includes>
    <includes id="X86__64Backend_8h" name="X86_64Backend.h" local="yes" import="no" module="no" objc="no">backend/x86_64/X86_64Backend.h</includes>
    <member kind="function">
      <type>int</type>
      <name>main</name>
      <anchorfile>main_8cpp.html</anchorfile>
      <anchor>a8b3937110c04eb1e952d79abbfe1eb16</anchor>
      <arglist>(int argn, const char **argv)</arglist>
    </member>
  </compound>
  <compound kind="file">
    <name>SymbolTable.cpp</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>SymbolTable_8cpp.html</filename>
    <includes id="SymbolTable_8h" name="SymbolTable.h" local="yes" import="no" module="no" objc="no">SymbolTable.h</includes>
  </compound>
  <compound kind="file">
    <name>SymbolTable.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>SymbolTable_8h.html</filename>
    <includes id="type_8h" name="type.h" local="yes" import="no" module="no" objc="no">type.h</includes>
    <class kind="struct">SymbolTable::Symbol</class>
    <class kind="class">SymbolTable</class>
  </compound>
  <compound kind="file">
    <name>type.h</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>type_8h.html</filename>
    <member kind="enumeration">
      <type></type>
      <name>Type</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>a1d1cfd8ffb84e947f82999c682b666a7</anchor>
      <arglist></arglist>
      <enumvalue file="type_8h.html" anchor="a1d1cfd8ffb84e947f82999c682b666a7a53f93baa3057821107c750323892fa92">INT</enumvalue>
      <enumvalue file="type_8h.html" anchor="a1d1cfd8ffb84e947f82999c682b666a7a027acd3aa6b1dd7f26119d3cf0f9a063">CHAR</enumvalue>
      <enumvalue file="type_8h.html" anchor="a1d1cfd8ffb84e947f82999c682b666a7a6d0c9fc747131795e6e5d0c5119f12cb">VOID</enumvalue>
      <enumvalue file="type_8h.html" anchor="a1d1cfd8ffb84e947f82999c682b666a7afd3e4ece78a7d422280d5ed379482229">DOUBLE</enumvalue>
      <enumvalue file="type_8h.html" anchor="a1d1cfd8ffb84e947f82999c682b666a7a3898da8e02a8d9adb19dc47479f51951">INT_PTR</enumvalue>
      <enumvalue file="type_8h.html" anchor="a1d1cfd8ffb84e947f82999c682b666a7ade937212d2bb0be154944d74fad69e02">CHAR_PTR</enumvalue>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>canConvertImplicitly</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>aa099f8833f524296ebbadb00e838ccad</anchor>
      <arglist>(Type from, Type to, bool isZeroLiteral=false)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>isIntegerType</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>aca4f5fb5b1e61df91113603b0b713b75</anchor>
      <arglist>(Type t)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>isPointer</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>a53689a812f2f0319647b5c9d89e86f4a</anchor>
      <arglist>(Type t)</arglist>
    </member>
    <member kind="function">
      <type>Type</type>
      <name>pointedType</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>a293162c85d6deeceaf337fb79b6ab85e</anchor>
      <arglist>(Type t)</arglist>
    </member>
    <member kind="function">
      <type>Type</type>
      <name>pointerTo</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>a53a0f1b4ffe4528f5b46e1eca153421b</anchor>
      <arglist>(Type t)</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>sizeOf</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>a7d572a39c6d394c4846527a0345cbfca</anchor>
      <arglist>(Type t)</arglist>
    </member>
    <member kind="function">
      <type>Type</type>
      <name>type_conversion</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>a16273350e973f0a4fd4eeb347ae33a7b</anchor>
      <arglist>(Type left, Type right)</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>typeToString</name>
      <anchorfile>type_8h.html</anchorfile>
      <anchor>ab78d2956191d224de9b0e15932cb882a</anchor>
      <arglist>(Type t)</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>ARMBackend</name>
    <filename>classARMBackend.html</filename>
    <base>Backend</base>
    <member kind="function">
      <type>void</type>
      <name>emit_conditional_branch</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>adf43ca9c112b2225a90a3dbf131ac638</anchor>
      <arglist>(const std::string &amp;test_addr, const std::string &amp;true_label, const std::string &amp;false_label, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_epilogue</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>a4d2c0527e04cd98e41db98d1aff381c3</anchor>
      <arglist>(std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_global_decl</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>ac65fa1c979b54d3ffc44199296efe5bd</anchor>
      <arglist>(const std::string &amp;name, Type t, int value, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_instr</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>aafa0b4bcb5e650f447feef37f7c9e4c6</anchor>
      <arglist>(Operation op, Type t, const std::vector&lt; std::string &gt; &amp;params, CFG *cfg, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_prologue</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>a857b22bcf8d5fd62d81fab4900fa5ee2</anchor>
      <arglist>(const std::string &amp;funcName, int frameSize, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_unconditional_jump</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>a29d95c16d6aaa44967ab06be0ff55d6f</anchor>
      <arglist>(const std::string &amp;label, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>var_to_addr</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>a58866cd729c64cead9811ca4abc99598</anchor>
      <arglist>(int index, int size) const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::string</type>
      <name>loc</name>
      <anchorfile>classARMBackend.html</anchorfile>
      <anchor>aa8cb014b091d7b32663525d648c11356</anchor>
      <arglist>(const std::string &amp;param, CFG *cfg) const</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>Backend</name>
    <filename>classBackend.html</filename>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>emit_conditional_branch</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a887b56fb482c3cc9c7c167f1057fd3ae</anchor>
      <arglist>(const std::string &amp;test_addr, const std::string &amp;true_label, const std::string &amp;false_label, std::ostream &amp;o)=0</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>emit_epilogue</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a330f70f8b55410a5cbc41d5ff754b26f</anchor>
      <arglist>(std::ostream &amp;o)=0</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>emit_global_decl</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a3eac97c1d33b5c446381fefdd05a1cbc</anchor>
      <arglist>(const std::string &amp;name, Type t, int value, std::ostream &amp;o)=0</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>emit_instr</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a631b9c81ebec45e516e4f4d7c2750452</anchor>
      <arglist>(Operation op, Type t, const std::vector&lt; std::string &gt; &amp;params, CFG *cfg, std::ostream &amp;o)=0</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>emit_prologue</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a57e6145e3e5061fee269618400663a64</anchor>
      <arglist>(const std::string &amp;funcName, int frameSize, std::ostream &amp;o)=0</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual void</type>
      <name>emit_unconditional_jump</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a4af4b626e1e99458dcc1e33d26aea983</anchor>
      <arglist>(const std::string &amp;label, std::ostream &amp;o)=0</arglist>
    </member>
    <member kind="function" virtualness="pure">
      <type>virtual std::string</type>
      <name>var_to_addr</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a2dceaffbdf307c8fe3b60da0c450e690</anchor>
      <arglist>(int index, int size) const =0</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual</type>
      <name>~Backend</name>
      <anchorfile>classBackend.html</anchorfile>
      <anchor>a698efd757600d75d866d98994a8c9252</anchor>
      <arglist>()=default</arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>BasicBlock</name>
    <filename>classBasicBlock.html</filename>
    <member kind="function">
      <type>void</type>
      <name>add_IRInstr</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>a130f2bd5c4267310ddf9d9f3d4ed1b82</anchor>
      <arglist>(Operation op, Type t, std::vector&lt; std::string &gt; params)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>BasicBlock</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>aa62fbd3b7277203a67740bb2b597581b</anchor>
      <arglist>(CFG *cfg, std::string entry_label)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gen_asm</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>ac6337806fb595f4aa9730992180ad1c0</anchor>
      <arglist>(std::ostream &amp;o)</arglist>
    </member>
    <member kind="variable">
      <type>CFG *</type>
      <name>cfg</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>a204455a067b3f3ad4c5652664a763a57</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>BasicBlock *</type>
      <name>exit_false</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>a8fa2b8fbdf5275fb15a7eac08e0ed0ea</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>BasicBlock *</type>
      <name>exit_true</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>ad7dfb0ec10a03ab548f308461e8701e7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::vector&lt; IRInstr * &gt;</type>
      <name>instrs</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>ae9dbbddf1830a5990ea08191534e156f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::string</type>
      <name>label</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>a7664c936791e5ea79f3a80208e97729d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::string</type>
      <name>test_var_name</name>
      <anchorfile>classBasicBlock.html</anchorfile>
      <anchor>ad1ee14abf738e696a394eaac94e1be3b</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>CFG</name>
    <filename>classCFG.html</filename>
    <member kind="function">
      <type>std::string</type>
      <name>add_array_to_symbol_table</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a3ac6ca43db4b4259f3427537e96734d2</anchor>
      <arglist>(const std::string &amp;sourceName, Type elemType, int arraySize)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>add_bb</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>aad1ed5a4e961c34bf396b1baae2daf52</anchor>
      <arglist>(BasicBlock *bb)</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>add_to_symbol_table</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a6fdaeb0d740d433e3984bb43eaf77457</anchor>
      <arglist>(const std::string &amp;sourceName, Type t)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>CFG</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>af5bdc4c6fb9c65df7c6d585f33cff6ce</anchor>
      <arglist>(const std::string &amp;funcName, Type returnType, const std::vector&lt; std::pair&lt; std::string, Type &gt; &gt; &amp;funcParams, Backend *backend, const std::vector&lt; std::string &gt; &amp;globalNames)</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>create_new_tempvar</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a010987e33de81e50380f288b256b7652</anchor>
      <arglist>(Type t)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>enterScope</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a5164e87cf2026c0e2d7586be1b380ffd</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gen_asm</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>ab132dae6497eecda6b309b6a3e45a318</anchor>
      <arglist>(std::ostream &amp;o)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gen_asm_epilogue</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a3c6e333383c335468e00cec1e6580ab4</anchor>
      <arglist>(std::ostream &amp;o)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gen_asm_prologue</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a5bd0ed56960127ee8ea52fd356307d5d</anchor>
      <arglist>(std::ostream &amp;o)</arglist>
    </member>
    <member kind="function">
      <type>Type</type>
      <name>get_return_type</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>ab0e5e02f062b5ddbcaa7c398e40e5694</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>int</type>
      <name>get_var_index</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a3c913b222d13a36bebd4312c43054cfb</anchor>
      <arglist>(const std::string &amp;name)</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>get_var_ir_name</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>ac6969c12ccfb3e4bcc7c645648abb30f</anchor>
      <arglist>(const std::string &amp;sourceName)</arglist>
    </member>
    <member kind="function">
      <type>Type</type>
      <name>get_var_type</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a926a7689e277fea250e90b957bd5df51</anchor>
      <arglist>(const std::string &amp;name)</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>IR_reg_to_asm</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a23ce67d00b7bd8198889fe4e9d0a6f9b</anchor>
      <arglist>(const std::string &amp;name)</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>leaveScope</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>ac5cb890069b604434afaa3a69ee7b08f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>new_BB_name</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>aed33b0e4cddb9526d28b2ef7d93fb04f</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="variable">
      <type>Backend *</type>
      <name>backend</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a0b6afcb302f19d6f65251486174237ce</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>BasicBlock *</type>
      <name>current_bb</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a37b50f8c106bb96c1ba23bba6bddacb7</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::string</type>
      <name>funcName</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a4de39c80de48008f88ea5713cc06149d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::vector&lt; std::string &gt;</type>
      <name>globalNames</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>afcdbf2bb0a87d2512b336c1fc082321f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::map&lt; std::string, Type &gt;</type>
      <name>globalTypes</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a49983ec8b20c8fbd6986286c3864abfa</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>std::map&lt; std::string, int &gt;</type>
      <name>ArraySize</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a1c8e09088cab282168d78e76ee2d0c80</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>std::vector&lt; BasicBlock * &gt;</type>
      <name>bbs</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a5838a3d36080ba1ee9bc5bb2e6f41319</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>std::vector&lt; std::pair&lt; std::string, Type &gt; &gt;</type>
      <name>funcParams</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a604680c2fb3570df04c4a12bdc3e5c7d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>std::vector&lt; std::string &gt;</type>
      <name>globals</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>aa82fe5cdab72dbba4b564da427b8960c</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>int</type>
      <name>nextBBnumber</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>afecab2ba5b16c25579c003999604c234</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>int</type>
      <name>nextFreeSymbolIndex</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a83e8aba81f1ee18f9b0e799329c77a59</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>int</type>
      <name>nextTempIndex</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a26c1498572e1865aadaf0c676b522527</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>int</type>
      <name>nextVarId</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a56913017f2eb48fe4d997bd96a599ed8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>Type</type>
      <name>returnType</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a79e50b5c7c3a67fa31109727d3e5a5e6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>std::map&lt; std::string, int &gt;</type>
      <name>SymbolIndex</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>aecc0649bf5947c6bc0111232a9095e4f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>SymbolTable</type>
      <name>symbolTable</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a71d7c20b26bf48430d55783ae3d067e3</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="protected">
      <type>std::map&lt; std::string, Type &gt;</type>
      <name>SymbolType</name>
      <anchorfile>classCFG.html</anchorfile>
      <anchor>a1937d3a87d7dbaa5eb48a728dd720098</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>CheckVisitor</name>
    <filename>classCheckVisitor.html</filename>
    <class kind="struct">CheckVisitor::FuncSignature</class>
    <member kind="function">
      <type>Type</type>
      <name>getExprType</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a6a8545d057373b0c51d893db3b7f3344</anchor>
      <arglist>(ifccParser::ExprContext *ctx) const</arglist>
    </member>
    <member kind="function">
      <type>const SymbolTable &amp;</type>
      <name>getSymbolTable</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>aced5e31bc55988f4698636ccd7ebfd6d</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>hasError</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a92c9c9a6ed7a8fa0d724649fc6f41f23</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitArray_assign_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a72e3c92d3a4aad4386b7cf4083045268</anchor>
      <arglist>(ifccParser::Array_assign_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitArray_decl</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a9b1d7303b50ee9cd3b8d93e23aa7361f</anchor>
      <arglist>(ifccParser::Array_declContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitBlock</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a1a7b85de0a27f71bab81db67a39d798e</anchor>
      <arglist>(ifccParser::BlockContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitBreak_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>aea73d5b9791b494e76b772982b038fb4</anchor>
      <arglist>(ifccParser::Break_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitCompound_assign_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>af5471b0e013633cec3bde2a8b92dd037</anchor>
      <arglist>(ifccParser::Compound_assign_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitCondition_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a1a4b4dfac85ba9da53911e8a0409277d</anchor>
      <arglist>(ifccParser::Condition_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitContinue_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ac7f48b55178d0fa89c917c92ccb1eb80</anchor>
      <arglist>(ifccParser::Continue_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDecl</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ae9365acd909a4eabfcdbc982eb7d862c</anchor>
      <arglist>(ifccParser::DeclContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDeref_assign_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a8a12399c9f99ec1b205ccba3e5c0b14e</anchor>
      <arglist>(ifccParser::Deref_assign_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDo_while_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a25cbb7a3e54ef5b09eb6e886d6bc3e45</anchor>
      <arglist>(ifccParser::Do_while_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprAddressOf</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a1cdaf6bacd43c7aef1be22d2aba7ebdf</anchor>
      <arglist>(ifccParser::ExprAddressOfContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprAddSub</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>aa2dc1f77c778c8c7850c359269d65ad3</anchor>
      <arglist>(ifccParser::ExprAddSubContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprArrayAccess</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a275dfe897f1aaca1be874ca459ff2ce7</anchor>
      <arglist>(ifccParser::ExprArrayAccessContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprAssign</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a294136433dbb30c00ae08a8b9036b7d0</anchor>
      <arglist>(ifccParser::ExprAssignContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprBitand</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a2b3fd9adf9c4bff545f67bc49aee746a</anchor>
      <arglist>(ifccParser::ExprBitandContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprBitor</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a4f70e770b11e6a4a23199cf55423235c</anchor>
      <arglist>(ifccParser::ExprBitorContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprBitxor</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a9be05fb326a94a5fd19577bd7221b0c4</anchor>
      <arglist>(ifccParser::ExprBitxorContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprCall</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ae425ec6482d721e0c7674314af8cbd2e</anchor>
      <arglist>(ifccParser::ExprCallContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprChar</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a175e8e51ead05670b418938d0431e16a</anchor>
      <arglist>(ifccParser::ExprCharContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprConst</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a0872c4650a3d60b0ac84436eb0b53797</anchor>
      <arglist>(ifccParser::ExprConstContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprDereference</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a0438d01d07c51fa9717dba3b9d492489</anchor>
      <arglist>(ifccParser::ExprDereferenceContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprEquality</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a8e0663aa3fb64d23cb2a73153e5a508f</anchor>
      <arglist>(ifccParser::ExprEqualityContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprId</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ab3c430f66788afbe8058fe4f6b48abad</anchor>
      <arglist>(ifccParser::ExprIdContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprLogicalAnd</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a94f981e6a6f5742bcb4f545c59c70d0d</anchor>
      <arglist>(ifccParser::ExprLogicalAndContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprLogicalOr</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a1648d0081c35206b9a27027cb3b47922</anchor>
      <arglist>(ifccParser::ExprLogicalOrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprMulDivMod</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a2d1f2489e5fac5476e91c5976cf7a639</anchor>
      <arglist>(ifccParser::ExprMulDivModContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprNot</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ac90bb6f573760d58c9b269b1c5395083</anchor>
      <arglist>(ifccParser::ExprNotContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprParen</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>aa9af930220d73620ba960ed1d60093dc</anchor>
      <arglist>(ifccParser::ExprParenContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPostDecr</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a80866bf601021fcabf177346e0386fae</anchor>
      <arglist>(ifccParser::ExprPostDecrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPostIncr</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a99711f3c3fe22aeb9bec3f098ecab1c2</anchor>
      <arglist>(ifccParser::ExprPostIncrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPreDecr</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>aa2c013253f07b52d57df27983442f9ff</anchor>
      <arglist>(ifccParser::ExprPreDecrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPreIncr</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ad559e8650673c3c318563c6111f432fe</anchor>
      <arglist>(ifccParser::ExprPreIncrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprRelational</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>acda3be83a58e4abdc1d55de253ea1cad</anchor>
      <arglist>(ifccParser::ExprRelationalContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprUnaryMinus</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a53b8e2517161be5e6e1be03e206fe98a</anchor>
      <arglist>(ifccParser::ExprUnaryMinusContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitFor_loop_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a53bc73e5985a9440cd3f17793f694341</anchor>
      <arglist>(ifccParser::For_loop_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitFunc_decl</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a90edb3ca582f655d6ee63f1d00f99f22</anchor>
      <arglist>(ifccParser::Func_declContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitFunc_def</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a8c63cf09298d3e3e42c90c1b6e8db05d</anchor>
      <arglist>(ifccParser::Func_defContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitPostIncrDecrStmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a43e3e8f3f51e812ebb1613e21ae4f857</anchor>
      <arglist>(ifccParser::PostIncrDecrStmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitPreIncrDecrStmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a6d49eb60ada52727dd4206a5d189a24b</anchor>
      <arglist>(ifccParser::PreIncrDecrStmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitProg</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a2720770ec84f77957658783635fc4b9f</anchor>
      <arglist>(ifccParser::ProgContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitReturn_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a4b4e6f5f56011a05deb02480a72eaf51</anchor>
      <arglist>(ifccParser::Return_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitSwitch_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>acaaddd2c6e43cb6503556b90cfdc3468</anchor>
      <arglist>(ifccParser::Switch_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitWhile_stmt</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a5dedeb8d57dadfbfcc28986c6109d682</anchor>
      <arglist>(ifccParser::While_stmtContext *ctx) override</arglist>
    </member>
    <member kind="variable">
      <type>std::map&lt; std::string, FuncSignature &gt;</type>
      <name>funcTable</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a4a10c39f91e442292edd800708cc84f6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Type</type>
      <name>currentReturnType</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>af9f7ef548c9bca20daa35a268b00ac4f</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>bool</type>
      <name>error</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ae5886c5ddc7a7abcf19f4b3f06ef1800</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::map&lt; ifccParser::ExprContext *, Type &gt;</type>
      <name>exprTypes</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ac2a7f1e2d477258d7831690dc41b1331</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>loopDepth</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>ab1ab21f21902dde404bf3faefc70e38a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>int</type>
      <name>switchDepth</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>a15a5350949ecdd95e04023a40f9476d8</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>SymbolTable</type>
      <name>symbolTable</name>
      <anchorfile>classCheckVisitor.html</anchorfile>
      <anchor>acb19bf75ec0c2997b6635e78c30eba18</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>CheckVisitor::FuncSignature</name>
    <filename>structCheckVisitor_1_1FuncSignature.html</filename>
    <member kind="variable">
      <type>std::vector&lt; Type &gt;</type>
      <name>paramTypes</name>
      <anchorfile>structCheckVisitor_1_1FuncSignature.html</anchorfile>
      <anchor>a2d3cf2bfbcafbee019655e82074c1bf0</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>Type</type>
      <name>returnType</name>
      <anchorfile>structCheckVisitor_1_1FuncSignature.html</anchorfile>
      <anchor>a20ae5aca8657e9853373dbc26995da29</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>IRGenVisitor</name>
    <filename>classIRGenVisitor.html</filename>
    <member kind="function">
      <type>void</type>
      <name>gen_asm_globals</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a314723a3acfc7d0363d2c609c60437f7</anchor>
      <arglist>(std::ostream &amp;o)</arglist>
    </member>
    <member kind="function">
      <type>const std::vector&lt; CFG * &gt; &amp;</type>
      <name>getCFGs</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a92f7fca0b21012c4db2292e02d1f3d68</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>IRGenVisitor</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>aa8f23c126551b857a65f943bc7e0521c</anchor>
      <arglist>(Backend *backend, const CheckVisitor &amp;check)</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitArray_assign_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ab548bd00ed6caaa850fa8d548dfd5955</anchor>
      <arglist>(ifccParser::Array_assign_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitArray_decl</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a42758ac193268b8e71aa7e9e3d756b01</anchor>
      <arglist>(ifccParser::Array_declContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitBlock</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a86b6c8c8d416fb211858336fdaad314d</anchor>
      <arglist>(ifccParser::BlockContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitBreak_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a28af5754612ad2d1f9f61b00bd08a411</anchor>
      <arglist>(ifccParser::Break_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitCompound_assign_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a73f3592d2674f01bad5706bcd3022724</anchor>
      <arglist>(ifccParser::Compound_assign_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitCondition_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ac65520fb4240a0dd37d046d5c79b7db0</anchor>
      <arglist>(ifccParser::Condition_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitContinue_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a4afdc8033226d393a8e7eb8312531b99</anchor>
      <arglist>(ifccParser::Continue_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDecl</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a2b49fe844a76e193e2e112f0a4e71606</anchor>
      <arglist>(ifccParser::DeclContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDeclarator</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a73ed465639e3047e756ae55be57c5b3c</anchor>
      <arglist>(ifccParser::DeclaratorContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDeref_assign_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ae7dca70780a49c5af207b4f06c623cf0</anchor>
      <arglist>(ifccParser::Deref_assign_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitDo_while_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ab8001b8145c3a15393d41174981ac41c</anchor>
      <arglist>(ifccParser::Do_while_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprAddressOf</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ae1d840700b1a10382d510c694c30d818</anchor>
      <arglist>(ifccParser::ExprAddressOfContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprAddSub</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a1c51e4498d516d8d3caa10b1d581c3e8</anchor>
      <arglist>(ifccParser::ExprAddSubContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprArrayAccess</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a6b75f9461b114b9d0a81026ce5e0a272</anchor>
      <arglist>(ifccParser::ExprArrayAccessContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprAssign</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a097bdb594e67435b4e678d89d96e692f</anchor>
      <arglist>(ifccParser::ExprAssignContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprBitand</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ad48db208962f1fb1b5f2ba8160887357</anchor>
      <arglist>(ifccParser::ExprBitandContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprBitor</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a1d5ae3069795c17bc544d7ca76f01672</anchor>
      <arglist>(ifccParser::ExprBitorContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprBitxor</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ad588bafc503a9bce74d97b3c5d352412</anchor>
      <arglist>(ifccParser::ExprBitxorContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprCall</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a84f9e6315f59052b0471a4d33aef370e</anchor>
      <arglist>(ifccParser::ExprCallContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprChar</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a3af979e637a74e1e34eda1bdf5741be9</anchor>
      <arglist>(ifccParser::ExprCharContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprConst</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a9c50e109b7db3ae093e34c9851a657fd</anchor>
      <arglist>(ifccParser::ExprConstContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprDereference</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a6dd83be21369aa26d760c3a3a60ab40e</anchor>
      <arglist>(ifccParser::ExprDereferenceContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprEquality</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ab252d8fb688f66b3e6d585729e251335</anchor>
      <arglist>(ifccParser::ExprEqualityContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprId</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a9a3f8e14d089c382dca0424d40376079</anchor>
      <arglist>(ifccParser::ExprIdContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprLogicalAnd</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a532423fde57ee27e5ecdc5ae348fd11e</anchor>
      <arglist>(ifccParser::ExprLogicalAndContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprLogicalOr</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a48a8de4c7cadf3e1b2de9a746ebc9256</anchor>
      <arglist>(ifccParser::ExprLogicalOrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprMulDivMod</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a2dad301b96a625e923963883ef1b5d5e</anchor>
      <arglist>(ifccParser::ExprMulDivModContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprNot</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a378d7fdb9d242c7faf9820322f68a3e8</anchor>
      <arglist>(ifccParser::ExprNotContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprParen</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>afe8bbf7a7c7f4eddcd4d5f626a300841</anchor>
      <arglist>(ifccParser::ExprParenContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPostDecr</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ac9fd66ef7ab2418d83bd191349de910e</anchor>
      <arglist>(ifccParser::ExprPostDecrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPostIncr</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>aabaf101a83222dc053ca8213934be770</anchor>
      <arglist>(ifccParser::ExprPostIncrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPreDecr</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a6b6568805ec572e3231ddcac1d279d76</anchor>
      <arglist>(ifccParser::ExprPreDecrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprPreIncr</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ab876c80837e4325461abc4f6e01baf58</anchor>
      <arglist>(ifccParser::ExprPreIncrContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprRelational</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a1c36f4e8d42b0c2200f3c026cc5476e6</anchor>
      <arglist>(ifccParser::ExprRelationalContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitExprUnaryMinus</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>aa54ad92e6b70b532eaf44863a0f8e226</anchor>
      <arglist>(ifccParser::ExprUnaryMinusContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitFor_loop_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ac189b0d174b04717742166cb91e88d7e</anchor>
      <arglist>(ifccParser::For_loop_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitFunc_decl</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a9f675723e504f6652fbe0a1522f2220c</anchor>
      <arglist>(ifccParser::Func_declContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitFunc_def</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a766b2343eb065200ebc97e47a2e2ad12</anchor>
      <arglist>(ifccParser::Func_defContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitPostIncrDecrStmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a61cda4b2916c8f0d7f8da0cdc8d895f4</anchor>
      <arglist>(ifccParser::PostIncrDecrStmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitPreIncrDecrStmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>afde682b135e7f3ed49a0b9bcf93217b2</anchor>
      <arglist>(ifccParser::PreIncrDecrStmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitProg</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a809553c55d21441dac72eb9ec8a45f16</anchor>
      <arglist>(ifccParser::ProgContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitReturn_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a6fb21b32a8a3377a2a77a466574416a3</anchor>
      <arglist>(ifccParser::Return_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitSwitch_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>aff96fcd9d314c3ade478ff8372e78ec3</anchor>
      <arglist>(ifccParser::Switch_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function" virtualness="virtual">
      <type>virtual antlrcpp::Any</type>
      <name>visitWhile_stmt</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a402fcfade79efd5b39d8ab8df42073cc</anchor>
      <arglist>(ifccParser::While_stmtContext *ctx) override</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>~IRGenVisitor</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a8b089ab846a6c522a1e850df9699466b</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::pair&lt; std::string, std::string &gt;</type>
      <name>evalBinary</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a6afff5b0b301e5d6f9d7fb69e10f676b</anchor>
      <arglist>(ifccParser::ExprContext *left, ifccParser::ExprContext *right)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>int</type>
      <name>getConstantValue</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a2d9ab342b83508f1ee198554afe95c24</anchor>
      <arglist>(const std::string &amp;varName) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::string</type>
      <name>insertConversion</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a0ddc29853571336904083a6b8a4e0c09</anchor>
      <arglist>(const std::string &amp;src, Type from, Type to)</arglist>
    </member>
    <member kind="function" protection="private">
      <type>bool</type>
      <name>isConstant</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a8386684ff79db345253177f4005e5f05</anchor>
      <arglist>(const std::string &amp;varName) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::string</type>
      <name>makeConstant</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a99003d7487819345f94f79b601a2b3be</anchor>
      <arglist>(int value) const</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Backend *</type>
      <name>backend</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a0951ed802304d734975d318676183e50</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::stack&lt; BasicBlock * &gt;</type>
      <name>breakTargetStack</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a13800ed0eb7abeb94a2d6f1334c0a5db</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>CFG *</type>
      <name>cfg</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>adf5b3a0690776419a212fdb582a4469a</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; CFG * &gt;</type>
      <name>cfgs</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a1e22014bc18ef766f1b76b90f740d573</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>const CheckVisitor &amp;</type>
      <name>check</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a2afb6e637fba309520bd2241ddcd2415</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::map&lt; std::string, int &gt;</type>
      <name>constValues</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>abea49890a57216af8e32e15778aca319</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::stack&lt; BasicBlock * &gt;</type>
      <name>continueTargetStack</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a8b08d1e8e7b163e3504b15e8f89b2b12</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Type</type>
      <name>currentDeclType</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a203df71caeadf45e90f378b38cb4ce57</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::map&lt; std::string, int &gt;</type>
      <name>globalInitialValues</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a5871aa0323cc4854645682b6298c2673</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; std::string &gt;</type>
      <name>globalOrderedNames</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a8f104cff18af0d8f9777287bc696b4ad</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::map&lt; std::string, Type &gt;</type>
      <name>globalTypesMap</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>a6ab5018a8c4379c96dd1cbde7111e845</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::stack&lt; std::pair&lt; BasicBlock *, BasicBlock * &gt; &gt;</type>
      <name>loopStack</name>
      <anchorfile>classIRGenVisitor.html</anchorfile>
      <anchor>ae9c213b46541b70be3c7f3d15797d79f</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>IRInstr</name>
    <filename>classIRInstr.html</filename>
    <member kind="typedef">
      <type>::Operation</type>
      <name>Operation</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>a485b215a88435bc2d8d90f533a5ff5c2</anchor>
      <arglist></arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>gen_asm</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>af90d353636665204099791b25349f676</anchor>
      <arglist>(std::ostream &amp;o)</arglist>
    </member>
    <member kind="function">
      <type></type>
      <name>IRInstr</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>aa1c1327bb7064e60a4ee9bb47a5fc710</anchor>
      <arglist>(BasicBlock *bb, Operation op, Type t, std::vector&lt; std::string &gt; params)</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>BasicBlock *</type>
      <name>bb</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>a0bf0264847ab1c69e99495f1456e3adf</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Operation</type>
      <name>op</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>aa245c38629c572258e4b1e86febb5da6</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; std::string &gt;</type>
      <name>params</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>afdf5e53969593927505c20e6acf19158</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable" protection="private">
      <type>Type</type>
      <name>t</name>
      <anchorfile>classIRInstr.html</anchorfile>
      <anchor>a449e6b5f75d186ce7975dbb72c416a6b</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="struct">
    <name>SymbolTable::Symbol</name>
    <filename>structSymbolTable_1_1Symbol.html</filename>
    <member kind="variable">
      <type>int</type>
      <name>arraySize</name>
      <anchorfile>structSymbolTable_1_1Symbol.html</anchorfile>
      <anchor>ab9c51af5305e179ee265312938017c24</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>int</type>
      <name>depth</name>
      <anchorfile>structSymbolTable_1_1Symbol.html</anchorfile>
      <anchor>a4bc5388037fb8e79d753c8e20c89bcd1</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::string</type>
      <name>irName</name>
      <anchorfile>structSymbolTable_1_1Symbol.html</anchorfile>
      <anchor>a047f11d893a78279fe30a050b385664d</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>std::string</type>
      <name>name</name>
      <anchorfile>structSymbolTable_1_1Symbol.html</anchorfile>
      <anchor>acebf255e8f10de2dad61d4e9cf187d5b</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>Type</type>
      <name>type</name>
      <anchorfile>structSymbolTable_1_1Symbol.html</anchorfile>
      <anchor>afe08e4d2f58112205bdcb3d7e7c2b166</anchor>
      <arglist></arglist>
    </member>
    <member kind="variable">
      <type>bool</type>
      <name>used</name>
      <anchorfile>structSymbolTable_1_1Symbol.html</anchorfile>
      <anchor>ab0f66ac24446f7433d4023a281830942</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>SymbolTable</name>
    <filename>classSymbolTable.html</filename>
    <class kind="struct">SymbolTable::Symbol</class>
    <member kind="function">
      <type>int</type>
      <name>currentDepth</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>a3e7b109b18eeb905563b82a2b1f05da5</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>declare</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>a3a3de8185c83cb0154a7ac47c7afdb95</anchor>
      <arglist>(const std::string &amp;name, Type t, const std::string &amp;irName=&quot;&quot;)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>declareArray</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>a7caa8c2c13028b4b048a0711b25561b7</anchor>
      <arglist>(const std::string &amp;name, Type elementType, int size, const std::string &amp;irName=&quot;&quot;)</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>empty</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>a3bd41d01a78b862747374dd58bc82ac0</anchor>
      <arglist>() const</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>enterScope</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>afc93e8362c52bde54822b808e3db5402</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>isDeclared</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>a76cf26e43f15b29a9a8f1078dce03530</anchor>
      <arglist>(const std::string &amp;name) const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>isDeclaredInCurrentScope</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>acc2e2479d1980db8f7281ee8ebe892a2</anchor>
      <arglist>(const std::string &amp;name) const</arglist>
    </member>
    <member kind="function">
      <type>std::map&lt; std::string, Symbol &gt;</type>
      <name>leaveScope</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>afa3decc3dcb0acb79fe06e91c92700d9</anchor>
      <arglist>()</arglist>
    </member>
    <member kind="function">
      <type>const Symbol &amp;</type>
      <name>lookup</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>ace671b1578af0b568d82025f51f8bee9</anchor>
      <arglist>(const std::string &amp;name) const</arglist>
    </member>
    <member kind="function">
      <type>bool</type>
      <name>markUsed</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>a2feea3cc4e86fb79b1911a8fdb13157d</anchor>
      <arglist>(const std::string &amp;name)</arglist>
    </member>
    <member kind="variable" protection="private">
      <type>std::vector&lt; std::map&lt; std::string, Symbol &gt; &gt;</type>
      <name>scopeStack</name>
      <anchorfile>classSymbolTable.html</anchorfile>
      <anchor>aa3c29dc3a71b42b4ebcf17ac5d5f559e</anchor>
      <arglist></arglist>
    </member>
  </compound>
  <compound kind="class">
    <name>X86_64Backend</name>
    <filename>classX86__64Backend.html</filename>
    <base>Backend</base>
    <member kind="function">
      <type>void</type>
      <name>emit_conditional_branch</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>ac6d04b6153c218086cedf83ab3058fb1</anchor>
      <arglist>(const std::string &amp;test_addr, const std::string &amp;true_label, const std::string &amp;false_label, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_epilogue</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>a51680f9828dac59ee23cbefb359bffda</anchor>
      <arglist>(std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_global_decl</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>ad712e12ed68c216da5d21c799a612722</anchor>
      <arglist>(const std::string &amp;name, Type t, int value, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_instr</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>a29d986aa4b21a7a64b88a1b3ce9d0484</anchor>
      <arglist>(Operation op, Type t, const std::vector&lt; std::string &gt; &amp;params, CFG *cfg, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_prologue</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>a4cc1f98ec713e8244cb34e84fa481a09</anchor>
      <arglist>(const std::string &amp;funcName, int frameSize, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>void</type>
      <name>emit_unconditional_jump</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>ae7f957db14062bd419f6f02124fba3d3</anchor>
      <arglist>(const std::string &amp;label, std::ostream &amp;o) override</arglist>
    </member>
    <member kind="function">
      <type>std::string</type>
      <name>var_to_addr</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>a700818acfdfc14dee33af62e07751aa7</anchor>
      <arglist>(int index, int size) const override</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::string</type>
      <name>get_register</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>abc9d3e25ea809b907807a4265f8f8482</anchor>
      <arglist>(const std::string &amp;base_name, Type t) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::string</type>
      <name>loc</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>ae13c367e9f3f4a986b4c30016d759723</anchor>
      <arglist>(const std::string &amp;param, CFG *cfg) const</arglist>
    </member>
    <member kind="function" protection="private">
      <type>std::string</type>
      <name>size_suffix</name>
      <anchorfile>classX86__64Backend.html</anchorfile>
      <anchor>a3e21a02679237afe07ad7a490e85a139</anchor>
      <arglist>(Type t) const</arglist>
    </member>
  </compound>
  <compound kind="dir">
    <name>4IF</name>
    <path>/home/axolt/Documents/4IF/</path>
    <filename>dir_f288011e9e08ee6854047311b204f560.html</filename>
    <dir>S2</dir>
  </compound>
  <compound kind="dir">
    <name>ARM</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/ARM/</path>
    <filename>dir_b6ebebbedf3b7f44c6e79d3e4074a9d3.html</filename>
    <file>ARMBackend.cpp</file>
    <file>ARMBackend.h</file>
  </compound>
  <compound kind="dir">
    <name>axolt</name>
    <path>/home/axolt/</path>
    <filename>dir_18d9b9740b0772890e445414c6a3ecea.html</filename>
    <dir>Documents</dir>
  </compound>
  <compound kind="dir">
    <name>backend</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/</path>
    <filename>dir_965e00f733a5c4dffd4cb0999c619911.html</filename>
    <dir>ARM</dir>
    <dir>x86_64</dir>
    <file>Backend.h</file>
  </compound>
  <compound kind="dir">
    <name>compiler</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/</path>
    <filename>dir_8c52c1b1ed3a2cab9861d0968b516d25.html</filename>
    <dir>backend</dir>
    <file>CheckVisitor.cpp</file>
    <file>CheckVisitor.h</file>
    <file>IR.cpp</file>
    <file>IR.h</file>
    <file>IRGenVisitor.cpp</file>
    <file>IRGenVisitor.h</file>
    <file>main.cpp</file>
    <file>SymbolTable.cpp</file>
    <file>SymbolTable.h</file>
    <file>type.h</file>
  </compound>
  <compound kind="dir">
    <name>Documents</name>
    <path>/home/axolt/Documents/</path>
    <filename>dir_6a336f4c90d09070485868f1f7b33b0b.html</filename>
    <dir>4IF</dir>
  </compound>
  <compound kind="dir">
    <name>home</name>
    <path>/home/</path>
    <filename>dir_43e0a1f539e00dcfa1a6bc4d4fee4fc2.html</filename>
    <dir>axolt</dir>
  </compound>
  <compound kind="dir">
    <name>New</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/</path>
    <filename>dir_5cc70f7e9ad94528405a9dc5b36840e5.html</filename>
    <dir>PLD-COMP</dir>
  </compound>
  <compound kind="dir">
    <name>PLD-COMP</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/</path>
    <filename>dir_ae2fc9a30b561ba93e4344d37b775321.html</filename>
    <dir>New</dir>
  </compound>
  <compound kind="dir">
    <name>PLD-COMP</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/</path>
    <filename>dir_ce3a1e04b5816e213a6190b08c85450c.html</filename>
    <dir>compiler</dir>
  </compound>
  <compound kind="dir">
    <name>S2</name>
    <path>/home/axolt/Documents/4IF/S2/</path>
    <filename>dir_9d2823ae9c05d6bc83a2abe0812a6997.html</filename>
    <dir>PLD-COMP</dir>
  </compound>
  <compound kind="dir">
    <name>x86_64</name>
    <path>/home/axolt/Documents/4IF/S2/PLD-COMP/New/PLD-COMP/compiler/backend/x86_64/</path>
    <filename>dir_29416a9cfc35a95c2396fd2a0bfc89a0.html</filename>
    <file>X86_64Backend.cpp</file>
    <file>X86_64Backend.h</file>
  </compound>
</tagfile>
